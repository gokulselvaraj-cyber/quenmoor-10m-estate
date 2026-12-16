# Iberia Hull Allocation

Underwriting authority limits apply to the iberia hull allocation; amounts above the limit go to a referral queue.
Every change to a iberia hull allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |
| line count | int | 5 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Underwriting team.
