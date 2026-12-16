# Broker Shipment

The nightly batch picks up open broker shipment records and carries them into the bordereau extract.
Every change to a broker shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Operations team.
