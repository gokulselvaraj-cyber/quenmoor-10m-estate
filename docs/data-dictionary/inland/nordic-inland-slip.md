# Nordic Inland Slip

The nightly batch picks up open nordic inland slip records and carries them into the bordereau extract.
Finance reconciles the nordic inland slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Operations team.
