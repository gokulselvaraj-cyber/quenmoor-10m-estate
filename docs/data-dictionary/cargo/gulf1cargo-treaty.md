# Gulf1Cargo Treaty

Finance reconciles the gulf1cargo treaty totals against the ledger at the end of each period.
Every change to a gulf1cargo treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
