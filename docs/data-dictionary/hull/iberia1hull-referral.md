# Iberia1Hull Referral

Every change to a iberia1hull referral is written to the audit table with the user id and a timestamp.
The iberia1hull referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Claims team.
