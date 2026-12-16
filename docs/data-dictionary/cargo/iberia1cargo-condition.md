# Iberia1Cargo Condition

Every change to a iberia1cargo condition is written to the audit table with the user id and a timestamp.
Every change to a iberia1cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 16 |
| created ts | ts | 26 |
| priority | int | 3 |
| expiry date | date | 8 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Underwriting team.
