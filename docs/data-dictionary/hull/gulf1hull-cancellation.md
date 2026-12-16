# Gulf1Hull Cancellation

Finance reconciles the gulf1hull cancellation totals against the ledger at the end of each period.
Every change to a gulf1hull cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| line count | int | 5 |
| priority | int | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| currency code | code | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
