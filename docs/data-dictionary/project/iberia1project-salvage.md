# Iberia1Project Salvage

Every change to a iberia1project salvage is written to the audit table with the user id and a timestamp.
The iberia1project salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| created by | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
