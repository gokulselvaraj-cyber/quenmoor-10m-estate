# Nordic Reinsurance Policy

Finance reconciles the nordic reinsurance policy totals against the ledger at the end of each period.
Every change to a nordic reinsurance policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Reinsurance team.
