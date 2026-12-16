# Apac1Cargo Bordereau

Finance reconciles the apac1cargo bordereau totals against the ledger at the end of each period.
The apac1cargo bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
