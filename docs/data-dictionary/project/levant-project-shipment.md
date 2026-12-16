# Levant Project Shipment

The levant project shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant project shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
