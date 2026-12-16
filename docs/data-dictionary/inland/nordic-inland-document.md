# Nordic Inland Document

Every change to a nordic inland document is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic inland document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| currency code | code | 3 |
| net amount | dec | 15 |

Owner: Claims team.
