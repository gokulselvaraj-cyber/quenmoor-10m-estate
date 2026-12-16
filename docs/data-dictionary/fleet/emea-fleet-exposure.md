# Emea Fleet Exposure

The nightly batch picks up open emea fleet exposure records and carries them into the bordereau extract.
The emea fleet exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
