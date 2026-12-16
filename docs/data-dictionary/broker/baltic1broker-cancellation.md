# Baltic1Broker Cancellation

Every change to a baltic1broker cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1broker cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Claims team.
