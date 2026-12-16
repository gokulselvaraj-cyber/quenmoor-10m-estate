# Levant Reinsurance Deductible

The levant reinsurance deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant reinsurance deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Operations team.
