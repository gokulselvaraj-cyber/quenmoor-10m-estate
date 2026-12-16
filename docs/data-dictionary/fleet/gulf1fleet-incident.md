# Gulf1Fleet Incident

Every change to a gulf1fleet incident is written to the audit table with the user id and a timestamp.
The gulf1fleet incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
