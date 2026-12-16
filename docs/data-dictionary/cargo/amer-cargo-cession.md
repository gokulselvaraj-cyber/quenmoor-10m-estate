# Amer Cargo Cession

The amer cargo cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer cargo cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Operations team.
