# Emea2Inland Cancellation

Underwriting authority limits apply to the emea2inland cancellation; amounts above the limit go to a referral queue.
The emea2inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Reinsurance team.
