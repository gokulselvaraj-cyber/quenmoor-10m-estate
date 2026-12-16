# Gulf1Storage Recovery

Finance reconciles the gulf1storage recovery totals against the ledger at the end of each period.
The gulf1storage recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| created ts | ts | 26 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
