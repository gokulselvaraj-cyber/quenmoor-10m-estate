# Amer1Cargo Limit

Every change to a amer1cargo limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Operations team.
