#include "Client.hpp"
#include "Config.hpp"
#include "Logger.hpp"
#include "Protocol.hpp"

#include <RED4ext/RED4ext.hpp>
#include <RED4ext/Api/v1/EMainReason.hpp>
#include <RED4ext/Api/v1/PluginHandle.hpp>
#include <RED4ext/Api/v1/PluginInfo.hpp>
#include <RED4ext/Api/v1/Sdk.hpp>

#include <memory>

static std::unique_ptr<CPM::Client> g_client;

RED4EXT_C_EXPORT bool RED4EXT_CALL Main(
    RED4ext::v1::PluginHandle aHandle,
    RED4ext::v1::EMainReason aReason,
    const RED4ext::v1::Sdk* aSdk)
{
    switch (aReason)
    {
        case RED4ext::v1::EMainReason::Load:
        {
            CPM::Logger::Get().Open(
                CPM::DataDirectory() / "logs" / "CPMClient.log"
            );

            CPM::Logger::Get().Info(
                "CPM Client 0.0.1 carregado pelo RED4ext."
            );

            const auto config = CPM::LoadConnection();

            if (!config)
            {
                CPM::Logger::Get().Error(
                    "connection.json ausente ou invalido."
                );

                return true;
            }

            if (config->protocolVersion != CPM::Protocol::Version)
            {
                CPM::Logger::Get().Error(
                    "Versao do protocolo CPM incompativel."
                );

                return true;
            }

            g_client = std::make_unique<CPM::Client>();

            if (!g_client->Start(*config))
            {
                CPM::Logger::Get().Error(
                    "Nao foi possivel iniciar o CPM Client."
                );
            }

            break;
        }

        case RED4ext::v1::EMainReason::Unload:
        {
            if (g_client)
            {
                g_client->Stop();
                g_client.reset();
            }

            break;
        }

        default:
            break;
    }

    return true;
}

RED4EXT_C_EXPORT void RED4EXT_CALL Query(
    RED4ext::v1::PluginInfo* aInfo)
{
    aInfo->name = L"CPM Client";
    aInfo->author = L"CPM Team";
    aInfo->version = RED4EXT_V1_SEMVER(0, 0, 1);
    aInfo->runtime = RED4EXT_V1_RUNTIME_VERSION_LATEST;
    aInfo->sdk = RED4EXT_V1_SDK_VERSION_CURRENT;
}

RED4EXT_C_EXPORT uint32_t RED4EXT_CALL Supports()
{
    return RED4EXT_API_VERSION_1;
}
