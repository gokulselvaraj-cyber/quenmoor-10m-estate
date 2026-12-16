# Iberia1Storage Bordereau

The iberia1storage bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1storage bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Finance team.
