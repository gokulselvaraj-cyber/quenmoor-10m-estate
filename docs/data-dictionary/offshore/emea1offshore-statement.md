# Emea1Offshore Statement

The emea1offshore statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1offshore statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 10 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
