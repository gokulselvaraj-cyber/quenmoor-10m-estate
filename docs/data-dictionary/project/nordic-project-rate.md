# Nordic Project Rate

Finance reconciles the nordic project rate totals against the ledger at the end of each period.
The nightly batch picks up open nordic project rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Finance team.
