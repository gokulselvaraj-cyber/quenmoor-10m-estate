# Emea2Liability Incident

Underwriting authority limits apply to the emea2liability incident; amounts above the limit go to a referral queue.
The emea2liability incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 16 |
| cargo class | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |
| created by | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| line count | int | 5 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Claims team.
