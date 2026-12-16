# Amer Liability Container

Finance reconciles the amer liability container totals against the ledger at the end of each period.
The amer liability container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
