# Baltic Inland Currency

The baltic inland currency is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic inland currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
