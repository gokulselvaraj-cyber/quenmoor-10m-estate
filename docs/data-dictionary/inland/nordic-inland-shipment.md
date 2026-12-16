# Nordic Inland Shipment

Finance reconciles the nordic inland shipment totals against the ledger at the end of each period.
The nordic inland shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 10 |
| insured name | str | 60 |
| container count | int | 5 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
