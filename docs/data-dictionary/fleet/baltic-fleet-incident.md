# Baltic Fleet Incident

The nightly batch picks up open baltic fleet incident records and carries them into the bordereau extract.
Finance reconciles the baltic fleet incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
