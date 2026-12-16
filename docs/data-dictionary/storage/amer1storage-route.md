# Amer1Storage Route

The nightly batch picks up open amer1storage route records and carries them into the bordereau extract.
The amer1storage route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
