# Apac1Reinsurance Currency

Finance reconciles the apac1reinsurance currency totals against the ledger at the end of each period.
Every change to a apac1reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| quantity | int | 9 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
