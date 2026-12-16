# Gulf Fleet Excess

Finance reconciles the gulf fleet excess totals against the ledger at the end of each period.
The gulf fleet excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| peril code | code | 4 |
| country code | code | 2 |
| container count | int | 5 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
