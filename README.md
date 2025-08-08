# Server-and-client-development-based-on-gdbus-process-communication
Server and client development based on gdbus process communication
一 项目功能
基础功能
客户端修改服务端数据，服务端广播通知所有客户端。
    工程搭建：
        两个独立进程service和client，通过gdbug通信。
        工程独立：ServiceProject（服务端工程）和ClientProject（客户端工程），通过Cmake搭建。
        Service生成动态库libtrainning.so，client需依赖动态库运行。
        支持debug和release两个版本。
    实现效果：
        客户端通过命令菜单调用Set接口设置数据。
        服务端收到数据后修改并保存，并广播通知所有客户端。
        客户端调用Get接口可以获取最新的数据。
拓展功能
基础功能上增加接口，实现“文件传输”功能。
    项目要求：共享内存实现
        客户端读取文件，写入大小1K的共享内存。
        客户端通过dbus通知服务端从共享内存接收内容；
        若文件大于1k，客户端分包发送，服务端收到并组包成完整文件；
        进行文件MD5校验，保存完整文件。
    实现效果
        客户端通过命令菜单调用文件传输功能，并指定要发送的文件；
        服务端收到一包包文件，校验一致性，保存本地。

二 服务端客户端启动
1 第一个终端运行服务端：
项目目录下：
mkdir build
cd build
cmake ..
生成makefile
makefile
cd build/Service/build
./server_release

2 第二个第三个...运行客户端：
cd build/Client/build
./client_release
...

项目后续待开发：可以拓展为多线程。