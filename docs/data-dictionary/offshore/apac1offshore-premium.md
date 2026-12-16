# Apac1Offshore Premium

The apac1offshore premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1offshore premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| cargo class | code | 4 |
| quantity | int | 9 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| peril code | code | 4 |
| currency code | code | 3 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Operations team.
