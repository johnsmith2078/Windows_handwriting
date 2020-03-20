# Windows手写输入法

#### 使用说明
1. Tablet_PC_SDK_v1.7.exe 安装此文件，此工程将此文件安装到了C:\MicrosoftTablet目录下，文件见是开发SDK，开发完毕编译后，在部署的机器上不需要安装此文件；

   此SDK可在以下链接中下载：

   ```
   https://getintopc.com/softwares/development/microsoft-tablet-pc-sdk-free-download/
   ```

2. 在.pro中加入：

   ```
   QT       += axcontainer
   INCLUDEPATH +=C:\MicrosoftTablet\Include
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

5. ![效果](效果.gif)