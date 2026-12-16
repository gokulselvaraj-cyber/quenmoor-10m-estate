# Amer Liability Shipment

Every change to a amer liability shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer liability shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Finance team.
