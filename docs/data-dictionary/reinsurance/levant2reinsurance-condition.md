# Levant2Reinsurance Condition

Every change to a levant2reinsurance condition is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2reinsurance condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
