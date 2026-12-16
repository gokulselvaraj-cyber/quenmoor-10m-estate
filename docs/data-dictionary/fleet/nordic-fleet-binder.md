# Nordic Fleet Binder

Finance reconciles the nordic fleet binder totals against the ledger at the end of each period.
The nightly batch picks up open nordic fleet binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Finance team.
