# Gulf1Transit Bordereau

Every change to a gulf1transit bordereau is written to the audit table with the user id and a timestamp.
The gulf1transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| priority | int | 3 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Finance team.
