# Iberia1Broker Document

Every change to a iberia1broker document is written to the audit table with the user id and a timestamp.
The iberia1broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| country code | code | 2 |
| vessel name | str | 40 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Operations team.
