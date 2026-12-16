# Baltic Offshore Surveyor

Underwriting authority limits apply to the baltic offshore surveyor; amounts above the limit go to a referral queue.
The baltic offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Finance team.
