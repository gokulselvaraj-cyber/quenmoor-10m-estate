# Levant2Reinsurance Recovery

The levant2reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2reinsurance recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
