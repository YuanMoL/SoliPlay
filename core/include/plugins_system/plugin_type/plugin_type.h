#pragma once
#include <plugins_system/plugin.h>
#include <iplugin_struct.h>

#include <mutex>

namespace SPPlugin {
	// 实例插件，负责实例通用周期管理，自动在卸载前销毁实例。一切子类仅负责附加元数据解析、业务函数映射
	class ObjectPlugin : public Plugin {
		friend class PluginInstance;
	public:
		ObjectPlugin(PluginMeta meta);
		~ObjectPlugin() = default;

	protected:
		// 纯路由方法
		// 创建实例
		SOLI_PLUGIN_INSTANCE routeCreateInstance();
		// 销毁实例
		void routeDestroyInstance(SOLI_PLUGIN_INSTANCE instance);

		// 钩子方法
		void onCreateInstance(void);
		void onDestroyInstance(void);
	private:
		std::mutex mtxCount_;
		unsigned int count_ = 0;

		CreateInstanceFunc createInstance_ = nullptr;
		DestroyInstanceFunc destroyInstance_ = nullptr;
	};
}
