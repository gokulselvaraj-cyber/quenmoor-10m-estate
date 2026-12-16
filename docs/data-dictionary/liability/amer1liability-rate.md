# Amer1Liability Rate

The amer1liability rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1liability rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| port of loading | str | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Claims team.
