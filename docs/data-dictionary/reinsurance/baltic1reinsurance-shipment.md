# Baltic1Reinsurance Shipment

The baltic1reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1reinsurance shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
