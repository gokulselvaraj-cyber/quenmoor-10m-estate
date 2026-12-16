# Emea2Inland Shipment

The emea2inland shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2inland shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Operations team.
