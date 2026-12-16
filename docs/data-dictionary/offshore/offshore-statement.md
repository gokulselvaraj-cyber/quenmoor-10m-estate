# Offshore Statement

The offshore statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| created ts | ts | 26 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Operations team.
