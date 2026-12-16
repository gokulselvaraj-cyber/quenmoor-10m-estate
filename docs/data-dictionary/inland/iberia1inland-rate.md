# Iberia1Inland Rate

The iberia1inland rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1inland rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Operations team.
