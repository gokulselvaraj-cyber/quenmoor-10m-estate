# Levant2Transit Coverage

Underwriting authority limits apply to the levant2transit coverage; amounts above the limit go to a referral queue.
Every change to a levant2transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| line count | int | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
