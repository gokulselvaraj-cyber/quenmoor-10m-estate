# Gulf Cargo Instalment

Finance reconciles the gulf cargo instalment totals against the ledger at the end of each period.
The nightly batch picks up open gulf cargo instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| net amount | dec | 15 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
