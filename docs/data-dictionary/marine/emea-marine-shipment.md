# Emea Marine Shipment

The emea marine shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea marine shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| remarks | str | 120 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
