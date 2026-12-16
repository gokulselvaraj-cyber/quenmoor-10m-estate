# Levant2Inland Invoice

Underwriting authority limits apply to the levant2inland invoice; amounts above the limit go to a referral queue.
The levant2inland invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
