# Emea Cargo Shipment

The emea cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea cargo shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
