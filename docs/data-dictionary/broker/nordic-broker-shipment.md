# Nordic Broker Shipment

The nordic broker shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic broker shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
