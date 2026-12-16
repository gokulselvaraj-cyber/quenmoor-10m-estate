# Baltic Marine Excess

The baltic marine excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic marine excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Underwriting team.
