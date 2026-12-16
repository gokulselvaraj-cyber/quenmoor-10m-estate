# Nordic Fleet Shipment

Every change to a nordic fleet shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic fleet shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
