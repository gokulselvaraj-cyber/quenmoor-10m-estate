# Emea2Storage Ledger

Every change to a emea2storage ledger is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2storage ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
