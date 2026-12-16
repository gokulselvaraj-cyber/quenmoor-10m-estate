# Apac Marine Shipment

Every change to a apac marine shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac marine shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Operations team.
