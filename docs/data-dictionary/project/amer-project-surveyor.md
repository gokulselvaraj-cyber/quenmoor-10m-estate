# Amer Project Surveyor

Underwriting authority limits apply to the amer project surveyor; amounts above the limit go to a referral queue.
The amer project surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
