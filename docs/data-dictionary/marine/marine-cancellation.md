# Marine Cancellation

Every change to a marine cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the marine cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| treaty ref | str | 12 |

Owner: Underwriting team.
