# Gulf1Liability Shipment

Every change to a gulf1liability shipment is written to the audit table with the user id and a timestamp.
Every change to a gulf1liability shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Finance team.
