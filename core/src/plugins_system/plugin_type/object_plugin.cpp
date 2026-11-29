#include <plugins_system/plugin_type/plugin_type.h>
#include <plugins_system/host_api/host_api.h>
#include <log_system.h>

namespace SPPlugin {
	ObjectPlugin::ObjectPlugin(PluginMeta meta) : Plugin(meta) {
		createInstance_ = nullptr;
		destroyInstance_ = nullptr;
		count_ = 0;
	}
	
	SOLI_PLUGIN_INSTANCE ObjectPlugin::routeCreateInstance() {
		return createInstance_(SPHost::getHostAPI());
	}

	void ObjectPlugin::routeDestroyInstance(SOLI_PLUGIN_INSTANCE instance) {
		destroyInstance_(instance);
	}

	// 钩子方法
	void ObjectPlugin::onCreateInstance(void) {
		std::lock_guard<std::mutex> lock(mtxCount_);

		if (!count_) {
			loadPlugin();
			createInstance_ = (CreateInstanceFunc)getFuncAddress("createInstance");
			destroyInstance_ = (DestroyInstanceFunc)getFuncAddress("destroyInstance");
		}
		++count_;
	}

	void ObjectPlugin::onDestroyInstance(void) {
		std::lock_guard<std::mutex> lock(mtxCount_);

		--count_;
		if (!count_) {
			unloadPlugin();
			createInstance_ = nullptr;
			destroyInstance_ = nullptr;
		}
	}
}
