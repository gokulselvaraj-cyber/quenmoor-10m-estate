# Gulf1Fleet Treaty

The nightly batch picks up open gulf1fleet treaty records and carries them into the bordereau extract.
Finance reconciles the gulf1fleet treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| container count | int | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Operations team.
