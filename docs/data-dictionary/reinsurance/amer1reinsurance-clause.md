# Amer1Reinsurance Clause

Every change to a amer1reinsurance clause is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1reinsurance clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 10 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| currency code | code | 3 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Underwriting team.
