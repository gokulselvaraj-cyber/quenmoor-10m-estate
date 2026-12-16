# Nordic1Marine Cancellation

Finance reconciles the nordic1marine cancellation totals against the ledger at the end of each period.
Every change to a nordic1marine cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Operations team.
