# Levant Fleet Shipment

The levant fleet shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant fleet shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| status code | code | 3 |
| sum insured | dec | 15 |

Owner: Underwriting team.
