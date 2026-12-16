# Nordic Offshore Shipment

Finance reconciles the nordic offshore shipment totals against the ledger at the end of each period.
The nordic offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Underwriting team.
