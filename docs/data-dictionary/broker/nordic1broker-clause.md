# Nordic1Broker Clause

Every change to a nordic1broker clause is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1broker clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| peril code | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Claims team.
