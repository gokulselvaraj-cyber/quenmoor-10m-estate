# Gulf Fleet Commission

Finance reconciles the gulf fleet commission totals against the ledger at the end of each period.
The nightly batch picks up open gulf fleet commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| container count | int | 5 |

Owner: Finance team.
