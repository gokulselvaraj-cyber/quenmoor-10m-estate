# Emea1Cargo Deductible

The emea1cargo deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1cargo deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| peril code | code | 4 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Claims team.
