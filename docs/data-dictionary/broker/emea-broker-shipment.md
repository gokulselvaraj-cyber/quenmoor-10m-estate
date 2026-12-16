# Emea Broker Shipment

Every change to a emea broker shipment is written to the audit table with the user id and a timestamp.
The emea broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |
| line count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| country code | code | 2 |
| priority | int | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Finance team.
