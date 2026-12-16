# Iberia Liability Salvage

Finance reconciles the iberia liability salvage totals against the ledger at the end of each period.
The iberia liability salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| line count | int | 5 |
| status code | code | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Operations team.
