# Iberia1Reinsurance Condition

The iberia1reinsurance condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1reinsurance condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Operations team.
