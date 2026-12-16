# Amer1Fleet Coverage

Underwriting authority limits apply to the amer1fleet coverage; amounts above the limit go to a referral queue.
Every change to a amer1fleet coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
