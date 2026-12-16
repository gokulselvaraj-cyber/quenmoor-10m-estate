# Nordic1Offshore Shipment

The nightly batch picks up open nordic1offshore shipment records and carries them into the bordereau extract.
The nordic1offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
