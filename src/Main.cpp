#include "Client.hpp"
#include "Config.hpp"
#include "Logger.hpp"
#include "Protocol.hpp"
#include <RED4ext/RED4ext.hpp>
#include <memory>
static std::unique_ptr<CPM::Client> s_client;
RED4EXT_C_EXPORT bool RED4EXT_CALL Main(RED4ext::PluginHandle,RED4ext::EMainReason reason,const RED4ext::Sdk*){if(reason==RED4ext::EMainReason::Load){CPM::Logger::Get().Open(CPM::DataDirectory()/"logs"/"CPMClient.log");CPM::Logger::Get().Info("CPM Client 0.0.1 carregado pelo RED4ext.");auto config=CPM::LoadConnection();if(!config){CPM::Logger::Get().Error("connection.json ausente ou inválido.");return true;}if(config->protocolVersion!=CPM::Protocol::Version){CPM::Logger::Get().Error("Protocolo incompatível.");return true;}s_client=std::make_unique<CPM::Client>();s_client->Start(*config);}else if(reason==RED4ext::EMainReason::Unload){if(s_client){s_client->Stop();s_client.reset();}}return true;}
RED4EXT_C_EXPORT void RED4EXT_CALL Query(RED4ext::PluginInfo* info){info->name=L"CPM Client";info->author=L"CPM Team";info->version=RED4EXT_SEMVER(0,0,1);info->runtime=RED4EXT_RUNTIME_LATEST;info->sdk=RED4EXT_SDK_LATEST;}
RED4EXT_C_EXPORT uint32_t RED4EXT_CALL Supports(){return RED4EXT_API_VERSION_LATEST;}
