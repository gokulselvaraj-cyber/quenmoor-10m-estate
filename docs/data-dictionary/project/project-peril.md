# Project Peril

The project peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a project peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| container count | int | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Operations team.
