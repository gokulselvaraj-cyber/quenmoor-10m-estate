# Iberia Inland Reconciliation

Finance reconciles the iberia inland reconciliation totals against the ledger at the end of each period.
The iberia inland reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Operations team.
