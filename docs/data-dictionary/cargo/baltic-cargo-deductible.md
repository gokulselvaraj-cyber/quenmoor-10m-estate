# Baltic Cargo Deductible

The nightly batch picks up open baltic cargo deductible records and carries them into the bordereau extract.
Finance reconciles the baltic cargo deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| quantity | int | 9 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
