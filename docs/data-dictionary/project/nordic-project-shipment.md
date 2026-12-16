# Nordic Project Shipment

The nordic project shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic project shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| line count | int | 5 |
| created by | str | 12 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
