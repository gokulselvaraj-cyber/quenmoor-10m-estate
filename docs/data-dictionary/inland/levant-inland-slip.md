# Levant Inland Slip

The nightly batch picks up open levant inland slip records and carries them into the bordereau extract.
Finance reconciles the levant inland slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| effective date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
