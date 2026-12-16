# Emea Offshore Lineslip

The emea offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea offshore lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
