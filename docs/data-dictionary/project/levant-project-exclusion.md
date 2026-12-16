# Levant Project Exclusion

Every change to a levant project exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Operations team.
