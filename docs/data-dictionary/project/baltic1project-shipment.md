# Baltic1Project Shipment

Finance reconciles the baltic1project shipment totals against the ledger at the end of each period.
The baltic1project shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 10 |
| remarks | str | 120 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Finance team.
