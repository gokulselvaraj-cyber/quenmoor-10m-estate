# Amer Transit Condition

Finance reconciles the amer transit condition totals against the ledger at the end of each period.
Every change to a amer transit condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 10 |
| currency code | code | 3 |
| country code | code | 2 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| effective date | date | 8 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
