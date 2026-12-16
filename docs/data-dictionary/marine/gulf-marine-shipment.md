# Gulf Marine Shipment

The nightly batch picks up open gulf marine shipment records and carries them into the bordereau extract.
Every change to a gulf marine shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| country code | code | 2 |
| vessel name | str | 40 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
