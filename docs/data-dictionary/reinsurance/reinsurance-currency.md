# Reinsurance Currency

Every change to a reinsurance currency is written to the audit table with the user id and a timestamp.
Finance reconciles the reinsurance currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
