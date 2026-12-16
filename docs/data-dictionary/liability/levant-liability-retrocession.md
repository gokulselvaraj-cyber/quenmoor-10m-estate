# Levant Liability Retrocession

Finance reconciles the levant liability retrocession totals against the ledger at the end of each period.
The levant liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| container count | int | 5 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
