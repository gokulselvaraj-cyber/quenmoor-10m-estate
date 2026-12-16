# Baltic Inland Limit

Finance reconciles the baltic inland limit totals against the ledger at the end of each period.
The nightly batch picks up open baltic inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Finance team.
