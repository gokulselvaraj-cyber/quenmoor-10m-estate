# Iberia Inland Referral

Every change to a iberia inland referral is written to the audit table with the user id and a timestamp.
The iberia inland referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |

Owner: Claims team.
