# Baltic1Fleet Condition

Finance reconciles the baltic1fleet condition totals against the ledger at the end of each period.
The nightly batch picks up open baltic1fleet condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Operations team.
