# Iberia1Inland Retrocession

Every change to a iberia1inland retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1inland retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| currency code | code | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Operations team.
