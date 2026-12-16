# Iberia1Cargo Depot

Underwriting authority limits apply to the iberia1cargo depot; amounts above the limit go to a referral queue.
Every change to a iberia1cargo depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| status code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Underwriting team.
