# Baltic Broker Condition

Finance reconciles the baltic broker condition totals against the ledger at the end of each period.
The baltic broker condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Claims team.
