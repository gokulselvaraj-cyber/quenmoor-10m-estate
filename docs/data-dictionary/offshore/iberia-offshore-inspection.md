# Iberia Offshore Inspection

The iberia offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia offshore inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Operations team.
