# Levant Broker Port

Finance reconciles the levant broker port totals against the ledger at the end of each period.
The levant broker port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| container count | int | 5 |
| priority | int | 3 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Operations team.
