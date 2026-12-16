# Emea1Liability Shipment

The emea1liability shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1liability shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Claims team.
