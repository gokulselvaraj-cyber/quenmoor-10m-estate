# Baltic Marine Deductible

Finance reconciles the baltic marine deductible totals against the ledger at the end of each period.
The baltic marine deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Operations team.
