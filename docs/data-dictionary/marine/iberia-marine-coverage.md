# Iberia Marine Coverage

Underwriting authority limits apply to the iberia marine coverage; amounts above the limit go to a referral queue.
Every change to a iberia marine coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
