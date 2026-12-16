# Baltic Project Journal

Every change to a baltic project journal is written to the audit table with the user id and a timestamp.
The baltic project journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| cargo class | code | 4 |
| line count | int | 5 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Operations team.
