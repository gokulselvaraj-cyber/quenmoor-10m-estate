# Levant2Fleet Shipment

The levant2fleet shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2fleet shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| cargo class | code | 4 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Underwriting team.
