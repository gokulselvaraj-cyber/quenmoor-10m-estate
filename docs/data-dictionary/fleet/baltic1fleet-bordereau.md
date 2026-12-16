# Baltic1Fleet Bordereau

The baltic1fleet bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1fleet bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| status code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Claims team.
