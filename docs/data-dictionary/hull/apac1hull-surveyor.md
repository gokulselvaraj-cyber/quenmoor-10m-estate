# Apac1Hull Surveyor

The apac1hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1hull surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Claims team.
