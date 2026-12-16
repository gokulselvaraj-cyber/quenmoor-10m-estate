# Apac1Reinsurance Retrocession

Every change to a apac1reinsurance retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1reinsurance retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
