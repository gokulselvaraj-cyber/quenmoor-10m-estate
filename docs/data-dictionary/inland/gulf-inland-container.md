# Gulf Inland Container

Finance reconciles the gulf inland container totals against the ledger at the end of each period.
The nightly batch picks up open gulf inland container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
