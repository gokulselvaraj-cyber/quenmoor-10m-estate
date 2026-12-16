# Apac Cargo Retrocession

Finance reconciles the apac cargo retrocession totals against the ledger at the end of each period.
Every change to a apac cargo retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| vessel name | str | 40 |

Owner: Underwriting team.
