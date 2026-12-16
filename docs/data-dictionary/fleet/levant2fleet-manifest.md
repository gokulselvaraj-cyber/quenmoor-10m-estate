# Levant2Fleet Manifest

Finance reconciles the levant2fleet manifest totals against the ledger at the end of each period.
The levant2fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
