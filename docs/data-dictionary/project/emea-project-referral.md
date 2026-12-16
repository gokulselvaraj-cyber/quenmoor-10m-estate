# Emea Project Referral

Underwriting authority limits apply to the emea project referral; amounts above the limit go to a referral queue.
The emea project referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| contact email | str | 80 |
| peril code | code | 4 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Underwriting team.
