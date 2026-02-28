#pragma once

#include <QAbstractListModel>
#include <QString>
#include <QList>

/**
 * SpelbookListModel — QAbstractListModel for SPELbook program entries.
 * Populated by parsing JSON from the lez_registry_list() FFI call.
 */
class SpelbookListModel : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        VersionRole,
        AuthorRole,
        IdlCidRole,
        ProgramIdRole,
        DescriptionRole,
    };
    Q_ENUM(Roles)

    explicit SpelbookListModel(QObject* parent = nullptr);
    ~SpelbookListModel() override = default;

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void loadFromJson(const QString& json);
    Q_INVOKABLE void clear();

signals:
    void countChanged();

private:
    struct Program {
        QString name;
        QString version;
        QString author;
        QString idlCid;
        QString programId;
        QString description;
    };

    QList<Program> m_programs;
};
