#include "lez_spelbook_module_plugin.h"
#include "spelbook_list_model.h"
#include "logos_api.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QByteArray>

LezSpelbookModulePlugin::LezSpelbookModulePlugin(QObject* parent)
    : QObject(parent)
{
    qDebug() << "LezSpelbookModulePlugin: Constructor";
}

LezSpelbookModulePlugin::~LezSpelbookModulePlugin()
{
    qDebug() << "LezSpelbookModulePlugin: Destructor";
}

void LezSpelbookModulePlugin::initLogos(LogosAPI* api)
{
    qDebug() << "LezSpelbookModulePlugin: initLogos";
    m_logosAPI = api;

    m_model = new SpelbookListModel(this);

    emit eventResponse("initialized", QVariantList() << "lez_spelbook_module" << "1.0.0");
}

/*static*/
QString LezSpelbookModulePlugin::callFfi(FfiJsonFn fn, const QString& argsJson)
{
    const QByteArray utf8 = argsJson.toUtf8();
    char* raw = fn(utf8.constData());
    if (!raw) {
        return QStringLiteral(R"({"success":false,"error":"FFI returned null"})");
    }
    QString result = QString::fromUtf8(raw);
    lez_registry_free_string(raw);
    return result;
}

QString LezSpelbookModulePlugin::listPrograms(const QString& walletPath, const QString& sequencerUrl)
{
    qDebug() << "LezSpelbookModulePlugin::listPrograms";

    QJsonObject obj;
    obj[QLatin1String("sequencer_url")] = sequencerUrl;
    obj[QLatin1String("wallet_path")] = walletPath;
    const QString argsJson = QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));

    const QString result = callFfi(&lez_registry_list, argsJson);
    emit eventResponse("programsListed", QVariantList() << result);
    return result;
}

QString LezSpelbookModulePlugin::getProgram(const QString& programId, const QString& walletPath, const QString& sequencerUrl)
{
    qDebug() << "LezSpelbookModulePlugin::getProgram id=" << programId;

    QJsonObject obj;
    obj[QLatin1String("program_id")] = programId;
    obj[QLatin1String("sequencer_url")] = sequencerUrl;
    obj[QLatin1String("wallet_path")] = walletPath;
    const QString argsJson = QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));

    return callFfi(&lez_registry_get_by_id, argsJson);
}

QString LezSpelbookModulePlugin::registerProgram(const QString& paramsJson, const QString& walletPath, const QString& sequencerUrl)
{
    qDebug() << "LezSpelbookModulePlugin::registerProgram";

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(paramsJson.toUtf8(), &err);
    QJsonObject obj;
    if (err.error == QJsonParseError::NoError && doc.isObject()) {
        obj = doc.object();
    }
    obj[QLatin1String("sequencer_url")] = sequencerUrl;
    obj[QLatin1String("wallet_path")] = walletPath;
    const QString argsJson = QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));

    const QString result = callFfi(&lez_registry_register, argsJson);

    QJsonDocument resultDoc = QJsonDocument::fromJson(result.toUtf8());
    if (resultDoc.isObject() && resultDoc.object().value(QLatin1String("success")).toBool()) {
        emit eventResponse("programRegistered", QVariantList() << result);
    }

    return result;
}
