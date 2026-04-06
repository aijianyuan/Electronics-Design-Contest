# 导入库文件
import time, os, sys
from media.sensor import *
from media.display import *
from media.media import *
from machine import FPIOA
from machine import UART


def init_serial():
    try:
        # 配置UART1引脚
        fpioa = FPIOA()
        fpioa.set_function(3, FPIOA.UART1_TXD)
        fpioa.set_function(4, FPIOA.UART1_RXD)

        # 初始化UART1
        serial_dev = UART(UART.UART1, 115200)
        serial_dev.write('Started!\r\n'.encode('utf-8'))
        return serial_dev
    except Exception as e:
        return None


def send_data(serial_dev, data):
    """通过串口发送数据"""
    if serial_dev:
        try:
            if not data.endswith('\r\n'):
                if data.endswith('\n'):
                    data = data[:-1] + '\r\n'
                else:
                    data = data + '\r\n'
            serial_dev.write(data.encode('utf-8'))
        except Exception as e:
            pass


def check_serial_response(serial_dev):
    """非阻塞地检查串口是否有数据"""
    if serial_dev:
        try:
            data = serial_dev.read()
            if data and len(data) > 0:
                return data.decode('utf-8').strip()
        except Exception as e:
            pass
    return None


def rect_detection(sensor, uart, img, rect_ack_state):
    # 定义矩形面积的最小和最大阈值
    MIN_AREA = 5000
    MAX_AREA = 17000

    valid_rects = []

    for r in img.find_rects(threshold=50000):
        img.draw_rectangle(r.rect(), color=(255, 0, 0), thickness=2)
        for p in r.corners(): img.draw_circle(p[0], p[1], 5, color=(0, 255, 0))

        # 计算矩形的面积
        area = r.w() * r.h()

        if MIN_AREA <= area <= MAX_AREA:
            valid_rects.append(r)

    if len(valid_rects) >= 2:
        # 按面积对有效矩形进行排序
        valid_rects.sort(key=lambda rect: rect.w() * rect.h(), reverse=True)
        outer_rect = valid_rects[0]
        inner_rect = valid_rects[1]

        # 获取外框矩形的四个角点
        outer_corners = outer_rect.corners()

        # 获取内框矩形的四个角点
        inner_corners = inner_rect.corners()

        # 在图像上标记角点
        for point in outer_corners:
            img.draw_circle(point[0], point[1], 8, color=(255, 255, 0), thickness=3)

        for point in inner_corners:
            img.draw_circle(point[0], point[1], 8, color=(0, 255, 255), thickness=3)

        # 发送矩形坐标信息
        if uart:
            # 检查外框是否已确认
            if rect_ack_state['outer'] == False:
                outer_str = "O:{},{};{},{};{},{};{},{}".format(
                    outer_corners[0][0], outer_corners[0][1],
                    outer_corners[1][0], outer_corners[1][1],
                    outer_corners[2][0], outer_corners[2][1],
                    outer_corners[3][0], outer_corners[3][1])
                send_data(uart, outer_str)

            # 检查内框是否已确认，只有在外框已确认的情况下才发送内框
            if rect_ack_state['outer'] == True and rect_ack_state['inner'] == False:
                inner_str = "I:{},{};{},{};{},{};{},{}".format(
                    inner_corners[0][0], inner_corners[0][1],
                    inner_corners[1][0], inner_corners[1][1],
                    inner_corners[2][0], inner_corners[2][1],
                    inner_corners[3][0], inner_corners[3][1])
                send_data(uart, inner_str)

    # 显示图像
    Display.show_image(img, x=round((800 - sensor.width()) / 2), y=round((480 - sensor.height()) / 2))

    # 返回是否完成了矩形识别（两个矩形都已确认）
    return rect_ack_state['outer'] and rect_ack_state['inner']

def laser_detection(sensor, uart, img):
    RED_LASER_THRESHOLD = [(10, 100, 26, 60, -20, 50)]
    GREEN_LASER_THRESHOLD = [(85, 100, -35, -5, -10, 25)]

    # 查找红色激光点
    red_blobs = img.find_blobs(RED_LASER_THRESHOLD, pixels_threshold=5, area_threshold=5, merge=True)
    if red_blobs:
        for blob in red_blobs:
            x = blob.cx()
            y = blob.cy()
            img.draw_cross(x, y, color=(255, 0, 0), size=10, thickness=2)
            if uart:
                send_data(uart, "R:{},{}?".format(x, y))

    # 查找绿色激光点
    green_blobs = img.find_blobs(GREEN_LASER_THRESHOLD, pixels_threshold=0, area_threshold=0, merge=True, margin=10)
    if green_blobs:
        for blob in green_blobs:
            x = blob.cx()
            y = blob.cy()
            img.draw_cross(x, y, color=(0, 255, 0), size=10, thickness=2)
            if uart:
                send_data(uart, "G:{},{}!".format(x, y))

    # 显示图片
    Display.show_image(img, x=round((800 - sensor.width()) / 2), y=round((480 - sensor.height()) / 2))
    return True


def main():
    uart = init_serial()
    sensor = Sensor(width=1280, height=960)
    sensor.reset()
    sensor.set_framesize(width=320, height=240)
    sensor.set_pixformat(Sensor.RGB565)

    Display.init(Display.ST7701, to_ide=True)
    MediaManager.init()
    sensor.run()

    # 矩形确认状态
    rect_ack_state = {'outer': False, 'inner': False}
    is_rect_mode = False  # 默认为色块检测模式
    clock = time.clock()

    while True:
        clock.tick()
        img = sensor.snapshot()

        # 检查串口响应
        response = check_serial_response(uart)
        if response:
            if 'OK_O' in response:
                rect_ack_state['outer'] = True
            elif 'OK_I' in response:
                rect_ack_state['inner'] = True
            elif 'START_RECT' in response:
                is_rect_mode = True
                rect_ack_state = {'outer': False, 'inner': False}
            elif 'STOP_LASER' in response:
                if is_rect_mode:
                    is_rect_mode = False
                    send_data(uart, "OK")  # 回应停止命令

        # 根据当前模式执行相应操作
        if is_rect_mode:
            rect_detection(sensor, uart, img, rect_ack_state)
        else:
            laser_detection(sensor, uart, img)


if __name__ == "__main__":
    main()

