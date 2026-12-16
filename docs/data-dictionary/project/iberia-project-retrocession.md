# Iberia Project Retrocession

Every change to a iberia project retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia project retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Operations team.
