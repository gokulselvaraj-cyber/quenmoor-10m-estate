# Emea1Cargo Shipment

The emea1cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1cargo shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Operations team.
