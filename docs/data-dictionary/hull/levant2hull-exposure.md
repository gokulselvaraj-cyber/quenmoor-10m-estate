# Levant2Hull Exposure

Every change to a levant2hull exposure is written to the audit table with the user id and a timestamp.
The levant2hull exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 10 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Finance team.
