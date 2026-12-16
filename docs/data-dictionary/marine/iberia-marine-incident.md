# Iberia Marine Incident

The iberia marine incident is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia marine incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| line count | int | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
