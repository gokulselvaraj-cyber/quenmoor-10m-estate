# Iberia1Broker Bordereau

Underwriting authority limits apply to the iberia1broker bordereau; amounts above the limit go to a referral queue.
The iberia1broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 10 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| country code | code | 2 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Claims team.
