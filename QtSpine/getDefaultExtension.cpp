#include<spine/Extension.h>
#include<spine/Bone.h>

// 必须在全局命名空间提供此工厂函数
spine::SpineExtension* spine::getDefaultExtension()
{
    spine::Bone::setYDown(false);
    static spine::DefaultSpineExtension instance;
    return &instance;
}