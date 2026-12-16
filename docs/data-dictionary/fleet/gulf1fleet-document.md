# Gulf1Fleet Document

Every change to a gulf1fleet document is written to the audit table with the user id and a timestamp.
The gulf1fleet document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 10 |
| settlement date | date | 8 |
| effective date | date | 8 |
| quantity | int | 9 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Reinsurance team.
