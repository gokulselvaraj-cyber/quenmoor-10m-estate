# Emea2Transit Hold

The emea2transit hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2transit hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| currency code | code | 3 |
| created by | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Claims team.
