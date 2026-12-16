# Levant Project Instalment

Underwriting authority limits apply to the levant project instalment; amounts above the limit go to a referral queue.
Every change to a levant project instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Operations team.
