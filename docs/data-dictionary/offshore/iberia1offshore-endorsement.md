# Iberia1Offshore Endorsement

The iberia1offshore endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1offshore endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Operations team.
