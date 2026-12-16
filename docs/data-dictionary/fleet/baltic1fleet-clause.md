# Baltic1Fleet Clause

Every change to a baltic1fleet clause is written to the audit table with the user id and a timestamp.
The baltic1fleet clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Underwriting team.
