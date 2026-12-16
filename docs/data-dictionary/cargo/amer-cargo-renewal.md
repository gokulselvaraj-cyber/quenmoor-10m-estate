# Amer Cargo Renewal

Underwriting authority limits apply to the amer cargo renewal; amounts above the limit go to a referral queue.
Every change to a amer cargo renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| priority | int | 3 |
| status code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| currency code | code | 3 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Claims team.
