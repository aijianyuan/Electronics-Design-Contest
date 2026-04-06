import time, os, sys, math
from media.sensor import *   # 摄像头接口
from media.display import *  # 显示接口
from media.media import *    # 其它 media 资源接口

# -------------------------
# 1. 颜色阈值（LAB 空间）——追红线
# -------------------------
# 已将灰度阈值改成红色阈值：
# (L_min, L_max, A_min, A_max, B_min, B_max)
RED_THRESHOLD = [(30, 100, 15, 127, 15, 127)]

# -------------------------
# 2. 三条“竖向 ROI”＋它们对应的权重（用来算偏离角度）
# -------------------------
ROIS = [
    (0, 200, 320, 40, 0.7),  # 底部 200~239, 权重 0.7
    (0, 100, 320, 40, 0.3),  # 中间 100~139, 权重 0.3
    (0,   0, 320, 40, 0.1)   # 顶部   0~39,  权重 0.1
]

# -------------------------
# 3. 在“最顶部 0~39 行”里，左右两端各 1/6 宽度的小 ROI
#    用来非阻塞地检测十字路口，只打印提示，不影响主循环
# -------------------------
# 320/6 ≈ 53 像素
CROSS_ROIS = [
    (0,   0, 53, 40),   # 左侧 0~52, 0~39
    (267, 0, 53, 40)    # 右侧 267~319, 0~39
]

# -------------------------
# 4. 如果在巡线检测里检测到“太大的 blob”（比如十字路口）就跳过该 ROI
#    不参与角度计算，同时动态重算有效权重和
# -------------------------
CROSS_BLOB_THRESHOLD = 200  # 当 blob 像素数 > 200 时，认为到达十字路口，不纳入角度计算
CROSS_BLOB_THRESHOLD_2 = 2000
# -------------------------
# 5. 摄像头初始化，改成彩色 RGB565
# -------------------------
sensor = Sensor(width=1280, height=960)
sensor.reset()
sensor.set_framesize(width=320, height=240)   # QVGA
sensor.set_pixformat(Sensor.RGB565)           # 彩色模式

# 显示、Media 初始化
Display.init(Display.ST7701, to_ide=True)
MediaManager.init()
sensor.run()

clock = time.clock()

while True:
    clock.tick()
    img = sensor.snapshot()

    # --------------------------------------------------
    # A. —— 非阻塞 “十字口检测” ——
    #    如果检测到，就在终端打印提示，但是不跳出/不 continue
    # --------------------------------------------------
    for cr in CROSS_ROIS:
        blobs = img.find_blobs(RED_THRESHOLD, roi=cr, merge=True)
        if blobs:
            # 如果想过滤噪点，可加个“像素面积 > 某个阈值”判断
            largest = max(blobs, key=lambda b: b.pixels())
            if largest.pixels() > CROSS_BLOB_THRESHOLD:
                # 在终端打印一次“Cross detected!”（不阻塞程序）
                print("Cross detected!")

                # 可视化：给检测到的区域画个框和十字
                img.draw_rectangle(cr, color=(255, 0, 0))
                img.draw_rectangle(largest.rect(), color=(0, 255, 0))
                img.draw_cross(largest.cx(), largest.cy(), color=(0, 255, 0))
                # 注意：这里没有 break，也没有 continue
                #       检测到了就打印并画图，然后继续下一个 cr，最终还会走主巡线逻辑
            else:
                # 虽然有 blob，但是太小，不算真正的横线
                img.draw_rectangle(cr, color=(100, 100, 100))
        else:
            # 可视化：如果该小 ROI 内没有红色 blob，也可以画一个灰色的框
            img.draw_rectangle(cr, color=(100, 100, 100))

    # --------------------------------------------------
    # B. —— 正常 “红色巡线” 逻辑 —— （改动：大 blob 排除 + 动态权重和）
    # --------------------------------------------------
    centroid_sum = 0.0
    total_weight = 0.0
    found_any = False

    for r in ROIS:
        x, y, w, h, weight = r
        blobs = img.find_blobs(RED_THRESHOLD, roi=(x, y, w, h), merge=True)
        if blobs:
            # 找到所有符合阈值的 blob，取最大
            largest_blob = max(blobs, key=lambda b: b.pixels())
            # 如果该 blob 面积过大，认为是十字路口的一部分，则跳过这个 ROI
            if largest_blob.pixels() > CROSS_BLOB_THRESHOLD_2:
                # 可视化：把这个 ROI 标示为红色边框，表示“检测到大块红色，跳过”
                img.draw_rectangle((x, y, w, h), color=(200, 0, 0))
                # 不纳入 centroid 计算，也不加权
                continue
            # 否则正常纳入角度计算
            img.draw_rectangle(largest_blob.rect())
            img.draw_cross(largest_blob.cx(), largest_blob.cy())

            centroid_sum += largest_blob.cx() * weight
            total_weight += weight
            found_any = True
        else:
            # 该 ROI 没有检测到红线，可选绘制一个灰色的 ROI 边框
            img.draw_rectangle((x, y, w, h), color=(80, 80, 80))

    if not found_any or total_weight == 0:
        # 如果 3 个 ROI 全部要么没找到红线，要么都因“太大 blob”被跳过
        print("Warning: 未检测到有效红线，或全部被识别为十字路口！")
        # 直接跳到下一帧（主巡线逻辑暂时跳过）
        continue

    # 计算加权质心并求偏离角度
    center_pos = centroid_sum / total_weight  # 0 ~ 320
    deflection_angle = -math.atan((center_pos - 160) / 120)
    deflection_angle = math.degrees(deflection_angle)

    # 在终端打印本帧的转向角度
    print("Turn Angle: %f" % deflection_angle)

    # 在图像左上角显示角度（白色字体）
    img.draw_string_advanced(2, 2, 20, str('%.1f' % deflection_angle), color=(255, 255, 255))

    # 把图像输出到 LCD
    Display.show_image(
        img,
        x=round((800 - sensor.width()) / 2),
        y=round((480 - sensor.height()) / 2)
    )

    # 打印帧率
    print(clock.fps())
