#include<spine/Extension.h>
#include<spine/Bone.h>
#include<mutex>

// 必须在全局命名空间提供此工厂函数
spine::SpineExtension* spine::getDefaultExtension()
{
    static std::once_flag flag;
    std::call_once(flag, []() {
        spine::Bone::setYDown(false);
    });
    static spine::DefaultSpineExtension instance;
    return &instance;
}