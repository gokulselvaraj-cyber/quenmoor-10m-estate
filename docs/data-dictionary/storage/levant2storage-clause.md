# Levant2Storage Clause

Finance reconciles the levant2storage clause totals against the ledger at the end of each period.
Every change to a levant2storage clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Operations team.
