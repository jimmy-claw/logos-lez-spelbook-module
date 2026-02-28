#ifndef LEZ_SPELBOOK_MODULE_PLUGIN_H
#define LEZ_SPELBOOK_MODULE_PLUGIN_H

#include <QObject>
#include <QString>
#include "lez_spelbook_module_interface.h"

#ifdef __cplusplus
extern "C" {
#endif
#include "lez_registry.h"
#ifdef __cplusplus
}
#endif

class LogosAPI;
class SpelbookListModel;

/**
 * LezSpelbookModulePlugin — Qt6 plugin wrapping the lez-registry-ffi C library
 * for SPELbook on-chain program registry operations.
 */
class LezSpelbookModulePlugin : public QObject, public LezSpelbookModuleInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID LezSpelbookModuleInterface_iid FILE "metadata.json")
    Q_INTERFACES(LezSpelbookModuleInterface PluginInterface)

public:
    explicit LezSpelbookModulePlugin(QObject* parent = nullptr);
    ~LezSpelbookModulePlugin() override;

    QString name() const override { return QStringLiteral("lez_spelbook_module"); }
    QString version() const override { return QStringLiteral("1.0.0"); }
    Q_INVOKABLE void initLogos(LogosAPI* api);

    Q_INVOKABLE QString listPrograms(const QString& walletPath, const QString& sequencerUrl) override;
    Q_INVOKABLE QString getProgram(const QString& programId, const QString& walletPath, const QString& sequencerUrl) override;
    Q_INVOKABLE QString registerProgram(const QString& paramsJson, const QString& walletPath, const QString& sequencerUrl) override;

signals:
    void eventResponse(const QString& eventName, const QVariantList& args);

private:
    LogosAPI* m_logosAPI = nullptr;
    SpelbookListModel* m_model = nullptr;

    using FfiJsonFn = char* (*)(const char*);
    static QString callFfi(FfiJsonFn fn, const QString& argsJson);
};

#endif // LEZ_SPELBOOK_MODULE_PLUGIN_H
