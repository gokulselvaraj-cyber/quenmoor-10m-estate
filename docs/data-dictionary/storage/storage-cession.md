# Storage Cession

The storage cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the storage cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Claims team.
