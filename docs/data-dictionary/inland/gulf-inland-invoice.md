# Gulf Inland Invoice

Finance reconciles the gulf inland invoice totals against the ledger at the end of each period.
Every change to a gulf inland invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| insured name | str | 60 |
| created ts | ts | 26 |
| priority | int | 3 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Finance team.
