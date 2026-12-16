# Baltic1Offshore Shipment

The baltic1offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1offshore shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Claims team.
