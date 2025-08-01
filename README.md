# QT集成Windows手写输入法

> 关键词：qt、手写输入法、手写识别、QML、Qt Widgets
>
> 此 Demo 是利用 Windows Tablet PC SDK，在Windows下实现手写识别功能。项目采用混合架构：QML作为现代化容器窗口，嵌入传统Qt Widgets实现手写输入界面。

![screenshot](screenshot.png)

## 主要功能

1. **手写识别**：基于Windows Ink API实现的高精度手写识别
2. **候选字选择**：提供6个候选字供用户快速选择
3. **光标控制**：左右箭头按钮用于精确控制输入光标位置
4. **隐藏/显示**：支持通过悬浮按钮快速切换手写键盘的显示状态
5. **现代化UI**：QML提供的美观界面，包含阴影、渐变、动画效果

## 简介

1. 此Demo使用Qt 6.8.1编写，采用CMake构建系统，支持Qt 6.x版本。
2. 项目架构：QML容器 + 嵌入式Qt Widgets对话框 + Windows Ink API。
3. 开发编译时需要安装 Tablet PC SDK，实际部署时不需要安装此SDK。
4. 支持手写识别、候选字选择、光标控制等功能。

## 使用步骤

1. Tablet_PC_SDK_v1.7.exe 安装此文件，此工程将此文件安装到了C:\MicrosoftTablet目录下，文件是开发SDK，开发完毕编译后，在部署的机器上不需要安装此文件；安装过程中，选择用户自定义安装 Custom，安装路径不要使用默认的，选择C:\MicrosoftTablet（没有则新建）。

   此SDK可在以下链接中下载，或在本文最后提供的链接上下载。

   ```
   https://getintopc.com/softwares/development/microsoft-tablet-pc-sdk-free-download/
   ```

2. CMake配置（CMakeLists.txt）：

   ```cmake
   find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets AxContainer Quick Qml Core5Compat)
   target_include_directories(${PROJECT_NAME} PRIVATE
       C:/MicrosoftTablet/Include  # SDK安装路径
   )
   ```

3. 在头文件中需包含以下头文件：

   ```
   Windows_handwriting\hand\handsinput.h 头文件中包含了C:\MicrosoftTablet\Include 中的以下头文件：
   #include <msinkaut_i.c>
   #include <msinkaut.h>
   ```

4. 直接编译会出错，需要注释掉以下文件中的两行：

   ```
   C:\MicrosoftTablet\Include\msinkaut.h 中的：
   475行：//void * __RPC_USER MIDL_user_allocate(size_t);
   
   C:\MicrosoftTablet\Include\tpcshrd.h 中的：
   59行：//void * __RPC_USER MIDL_user_allocate(size_t);
   ```

5. 编译运行：

   ```bash
   # 配置项目（从项目根目录）
   cmake -B build -G "MinGW Makefiles"
   
   # 构建项目
   cmake --build build
   
   # 可执行文件输出到：build/bin/Windows_handwriting.exe
   ```

## 项目结构

```
Windows_handwriting/
├── CMakeLists.txt      # CMake构建配置
├── main.cpp           # 应用入口，设置QML容器并嵌入Widget
├── main.qml           # QML容器窗口
├── DlgMain.cpp/h/ui   # 主对话框实现和手写区域
└── hand/
    └── handsinput.cpp/h  # Windows Ink API封装
```

## 核心代码

此Demo的核心代码如下，可以根据SDK自行编码调试，或下载源码修改调试：

```
void handsInput::inputInit(HWND hwnd)
{
	// 初始化 COM 接口
    CoInitialize(NULL);
    HRESULT hr;

    // 使用默认的识别器创建一个识别上下文
    // 这个上下文会被所有的识别对象使用
    hr = CoCreateInstance(CLSID_InkRecognizerContext,NULL, CLSCTX_INPROC_SERVER,IID_IInkRecognizerContext,(void **) &g_pIInkRecoContext);
    if (FAILED(hr)) {
        qDebug() << "没有安装手写识别软件=";
        return ;
    }
    // 创建一个墨迹收集对象
    hr = CoCreateInstance(CLSID_InkCollector,NULL, CLSCTX_INPROC_SERVER,IID_IInkCollector,(void **) &g_pIInkCollector);
    if (FAILED(hr))
        return ;

    // 获取墨迹对象的指针
    hr = g_pIInkCollector->get_Ink(&g_pIInkDisp);
    if (FAILED(hr))
        return ;

    // 将墨迹对象关联一个 hWnd 的窗口
    hr = g_pIInkCollector->put_hWnd((long)hwnd);
    if (FAILED(hr))
        return ;

    // 设置颜色
    IInkDrawingAttributes* p;
    if (SUCCEEDED(g_pIInkCollector->get_DefaultDrawingAttributes(&p)))
    {
        p->put_Color(RGB(0,0,255));
    }

    // 打开墨迹输入的开关
    hr = g_pIInkCollector->put_Enabled(VARIANT_TRUE);
    if (FAILED(hr))
        return ;

#if 1
    //设置手写只识别为一个字
    IInkRecognizerGuide *RecognizerGuide;
    hr = CoCreateInstance(CLSID_InkRecognizerGuide,NULL, CLSCTX_INPROC_SERVER,IID_IInkRecognizerGuide,(void **) &RecognizerGuide);
    if (FAILED(hr))
        return;
    InkRecoGuide recoguide;
    RECT rect;
    rect.bottom = 2;//不能为1
    rect.left = 0;
    rect.right = 2;//不能为1
    rect.top = 0;

    recoguide.rectWritingBox = rect;
    recoguide.rectDrawnBox = rect;
    recoguide.cRows = 1;//不要过大
    recoguide.cColumns = 1;
    recoguide.midline = -1;
    RecognizerGuide->put_GuideData(recoguide);
    g_pIInkRecoContext->putref_Guide(RecognizerGuide);
#endif
}

void handsInput::RegDataEx(InPutRltS &Rlts)
{
    // 将鼠标变为沙漏
    //	HCURSOR hCursor = ::SetCursor(::LoadCursor(NULL, IDC_WAIT));
    // 获取指向墨迹收集器的指针
    // 这个收集器是整个墨迹的快照
    if (!Rlts.empty())
    {
        Rlts.clear();
    }
    IInkStrokes* pIInkStrokes = NULL;
    HRESULT hr = g_pIInkDisp->get_Strokes(&pIInkStrokes);
    if (SUCCEEDED(hr))
    {
        // 将笔触收集器传递给识别器
        hr = g_pIInkRecoContext->putref_Strokes(pIInkStrokes);
        if (SUCCEEDED(hr))
        {
            // 识别
            IInkRecognitionResult* pIInkRecoResult = NULL;
            InkRecognitionStatus RecognitionStatus = IRS_NoError;

            hr = g_pIInkRecoContext->Recognize(&RecognitionStatus, &pIInkRecoResult);
            if (SUCCEEDED(hr) && (pIInkRecoResult!= NULL))
            {
                // 枚举可能的所有结果
                //                CComPtr<IInkRecognitionAlternates> spIInkRecoAlternates;
                IInkRecognitionAlternates* spIInkRecoAlternates;
                hr = pIInkRecoResult->AlternatesFromSelection(
                            0,                              // in: selection start
                            -1,                             // in: selection length; -1 means "up to the last one"
                            10,								// in: the number of alternates we're interested in
                            &spIInkRecoAlternates           // out: the receiving pointer
                            );
                long lCount = 0;
                if (SUCCEEDED(hr) && SUCCEEDED(spIInkRecoAlternates->get_Count(&lCount)))
                {
                    // 获取所有的识别结果
                    IInkRecognitionAlternate* pIInkRecoAlternate = NULL;
                    for (LONG iItem = 0; (iItem < lCount) && (iItem < 10); iItem++)
                    {
                        // Get the alternate string if there is one
                        if (SUCCEEDED(spIInkRecoAlternates->Item(iItem, &pIInkRecoAlternate)))
                        {
                            BSTR bstr = NULL;
                            if (SUCCEEDED(pIInkRecoAlternate->get_String(&bstr)))
                            {
                                InputRlt temp = {0};
                                QString str = QString::fromWCharArray(bstr);
                                //qDebug() << "字体=" << str.toUtf8().data();
                                strcpy(temp.rlt, str.toUtf8().data());
                                Rlts.push_back(temp);
                            }
                            pIInkRecoAlternate->Release();
                        }
                    }
                    //枚举结束，显示出来
                }
            }
            // 重置识别器内容
            g_pIInkRecoContext->putref_Strokes(NULL);
        }
        pIInkStrokes->Release();
    }
    // 重置鼠标
    //	::SetCursor(hCursor);
}
```

## 相关链接

SDK安装文件与源码包下载链接。