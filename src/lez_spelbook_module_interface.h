#ifndef LEZ_SPELBOOK_MODULE_INTERFACE_H
#define LEZ_SPELBOOK_MODULE_INTERFACE_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include "interface.h"

/**
 * Interface for the LezSpelbookModule — browse and register LEZ programs
 * in the on-chain SPELbook registry.
 */
class LezSpelbookModuleInterface : public PluginInterface
{
public:
    virtual ~LezSpelbookModuleInterface() = default;

    /**
     * List all registered programs.
     * @param walletPath  Path to wallet file
     * @param sequencerUrl  Sequencer endpoint URL
     * @return JSON { "success": true, "programs": [...] }
     */
    Q_INVOKABLE virtual QString listPrograms(const QString& walletPath, const QString& sequencerUrl) = 0;

    /**
     * Get a single program by ID.
     * @param programId  On-chain program identifier
     * @param walletPath  Path to wallet file
     * @param sequencerUrl  Sequencer endpoint URL
     * @return JSON { "success": true, "program": { ... } }
     */
    Q_INVOKABLE virtual QString getProgram(const QString& programId, const QString& walletPath, const QString& sequencerUrl) = 0;

    /**
     * Register a new program in the SPELbook registry.
     * @param paramsJson  JSON with name, version, program_id, description, idl_cid, wallet_path, tags
     * @param walletPath  Path to wallet file
     * @param sequencerUrl  Sequencer endpoint URL
     * @return JSON { "success": true, "tx_hash": "0x..." }
     */
    Q_INVOKABLE virtual QString registerProgram(const QString& paramsJson, const QString& walletPath, const QString& sequencerUrl) = 0;
};

#define LezSpelbookModuleInterface_iid "org.logos.LezSpelbookModuleInterface"
Q_DECLARE_INTERFACE(LezSpelbookModuleInterface, LezSpelbookModuleInterface_iid)

#endif // LEZ_SPELBOOK_MODULE_INTERFACE_H
