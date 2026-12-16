# Iberia Hull Shipment

The iberia hull shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.
