# Emea1Broker Shipment

The nightly batch picks up open emea1broker shipment records and carries them into the bordereau extract.
Every change to a emea1broker shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Finance team.
