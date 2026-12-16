# Apac1Reinsurance Slip

Every change to a apac1reinsurance slip is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1reinsurance slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| created by | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |

Owner: Claims team.
