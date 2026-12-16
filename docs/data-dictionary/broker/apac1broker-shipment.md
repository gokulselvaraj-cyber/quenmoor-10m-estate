# Apac1Broker Shipment

Every change to a apac1broker shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1broker shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Underwriting team.
