# Emea1Project Tariff

Every change to a emea1project tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1project tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
