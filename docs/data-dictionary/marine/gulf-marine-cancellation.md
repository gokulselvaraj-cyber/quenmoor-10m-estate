# Gulf Marine Cancellation

Finance reconciles the gulf marine cancellation totals against the ledger at the end of each period.
Every change to a gulf marine cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| currency code | code | 3 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| container count | int | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Finance team.
