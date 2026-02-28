#include "spelbook_list_model.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

SpelbookListModel::SpelbookListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

int SpelbookListModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return m_programs.size();
}

QVariant SpelbookListModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_programs.size())
        return {};

    const Program& p = m_programs.at(index.row());
    switch (static_cast<Roles>(role)) {
        case NameRole:        return p.name;
        case VersionRole:     return p.version;
        case AuthorRole:      return p.author;
        case IdlCidRole:      return p.idlCid;
        case ProgramIdRole:   return p.programId;
        case DescriptionRole: return p.description;
        default:              return {};
    }
}

QHash<int, QByteArray> SpelbookListModel::roleNames() const
{
    return {
        { NameRole,        "name"        },
        { VersionRole,     "version"     },
        { AuthorRole,      "author"      },
        { IdlCidRole,      "idlCid"      },
        { ProgramIdRole,   "programId"   },
        { DescriptionRole, "description" },
    };
}

void SpelbookListModel::loadFromJson(const QString& json)
{
    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8(), &err);
    if (err.error != QJsonParseError::NoError) return;

    const QJsonObject root = doc.object();
    if (!root.value(QLatin1String("success")).toBool()) return;

    const QJsonArray programs = root.value(QLatin1String("programs")).toArray();
    QList<Program> parsed;
    parsed.reserve(programs.size());

    for (const QJsonValue& v : programs) {
        if (!v.isObject()) continue;
        const QJsonObject p = v.toObject();
        Program prog;
        prog.name        = p.value(QLatin1String("name")).toString();
        prog.version     = p.value(QLatin1String("version")).toString();
        prog.author      = p.value(QLatin1String("author")).toString();
        prog.idlCid      = p.value(QLatin1String("idl_cid")).toString();
        prog.programId   = p.value(QLatin1String("program_id")).toString();
        prog.description = p.value(QLatin1String("description")).toString();
        parsed.append(prog);
    }

    beginResetModel();
    m_programs = parsed;
    endResetModel();
    emit countChanged();
}

void SpelbookListModel::clear()
{
    beginResetModel();
    m_programs.clear();
    endResetModel();
    emit countChanged();
}
