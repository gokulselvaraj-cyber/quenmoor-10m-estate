# Iberia Fleet Salvage

Underwriting authority limits apply to the iberia fleet salvage; amounts above the limit go to a referral queue.
The iberia fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| status code | code | 3 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Operations team.
