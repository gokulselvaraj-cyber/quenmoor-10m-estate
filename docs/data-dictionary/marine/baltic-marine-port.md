# Baltic Marine Port

The baltic marine port is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic marine port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| contact email | str | 80 |
| cargo class | code | 4 |
| remarks | str | 120 |

Owner: Operations team.
