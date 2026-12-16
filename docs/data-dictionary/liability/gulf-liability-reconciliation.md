# Gulf Liability Reconciliation

The nightly batch picks up open gulf liability reconciliation records and carries them into the bordereau extract.
Finance reconciles the gulf liability reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Finance team.
