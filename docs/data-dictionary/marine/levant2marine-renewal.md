# Levant2Marine Renewal

Every change to a levant2marine renewal is written to the audit table with the user id and a timestamp.
The levant2marine renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Finance team.
