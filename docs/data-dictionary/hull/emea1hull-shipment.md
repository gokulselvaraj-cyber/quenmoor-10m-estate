# Emea1Hull Shipment

Finance reconciles the emea1hull shipment totals against the ledger at the end of each period.
The emea1hull shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
