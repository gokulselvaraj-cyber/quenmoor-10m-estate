# Nordic Project Excess

The nightly batch picks up open nordic project excess records and carries them into the bordereau extract.
The nightly batch picks up open nordic project excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
