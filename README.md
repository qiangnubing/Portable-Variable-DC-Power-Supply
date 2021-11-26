# 便携式可调直流电源

观看该项目可点击视频：XXXXXXXXXXXXXXXXXXXXXXX

### 项目介绍

由于传统数字可调电源体积太大且需要插市电，出差携带很不方便，于是便自己制作了一款便携式数字可调电源。大小类似手机充电宝，内置锂电池能自供电，还能调整输出的电压电流。

便携式可调直流电源主要有以下特性：
1. 输出电压0.70V-22.00V连续可调，实测最大纹波为200mV(22V输出)。
2. 输出电流0.001A-2.000A连续可调，输出超过设定电流自动切换为恒流模式输出(正常为恒压模式输出)。
3. 显示屏亮度五级可调，实时显示电压、电流、功率等信息。
4. 四个实体按键，可对输出电压、电流、背光、输出开关进行设置。
5. 充电接口为TPYEC接口，最大充电电流1.5A，支持边冲边放(此模式下最大输出功率将降低)。
6. 输出接口为按压式接线端子，方便接线。
7. 实测待机功耗为0.32mA，配合8000mAh电池，理论上待机时间可达2.8年。

### 硬件架构

硬件主要由电路板、锂电池、液晶屏、3D打印外壳和若干螺丝螺柱构成。

**电路板说明：** 

![PCB-正面](https://gitee.com/lv_tong/Portable-Variable-DC-Power-Supply/raw/master/4.Images/PCB-%E6%AD%A3%E9%9D%A2.jpg "PCB-正面")

![PCB-背面](https://gitee.com/lv_tong/Portable-Variable-DC-Power-Supply/raw/master/4.Images/PCB-%E8%83%8C%E9%9D%A2.jpg "PCB-背面")

**锂电池说明：**

我所用的[电池](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.31b92e8dlyA6oc&id=610395536270&_u=g7t9quq8c1c)容量为8000MAh，尺寸为100mm×60mm×9mm(长×宽×厚)。也可选择其他电池购买，尺寸符合上述要求即可。

**液晶屏说明：**

屏幕模组为单色点阵液晶，分辨率为128*64，主要分为两个部分：[液晶屏](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.6c012e8dXCnkcR&id=526993827339&_u=g7t9quq15e7)和[背光板](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.6c012e8dXCnkcR&id=527041765378&_u=g7t9quq96ad)。

因不同液晶屏的接口方式、驱动程序或有不同，目前硬件及程序只支持当前液晶屏，其他液晶屏大概率不能支持，所以尽量选择同款液晶。

**外壳说明：**

外壳分为上下两部分，可使用3D打印机制作。模型文件放在Model文件夹里，可以自行查看，这里不在赘述。

**螺丝螺柱说明：**

螺丝：M3*5(4个)、M3*9(4个)
螺柱：M3*13(4个)

**组装说明：**

![输入图片说明](https://gitee.com/lv_tong/Portable-Variable-DC-Power-Supply/raw/master/4.Images/%E7%BB%84%E8%A3%85.gif "在这里输入图片标题")

### 软件架构

1. 程序设计: Keil5
2. PCB设计：AltiumDseigner2020
3. 外壳设计：Fusion360

### 使用说明

XXXXXXXXXXXXXXXXXXXXXXX

### 参与贡献

1. 吕桐
