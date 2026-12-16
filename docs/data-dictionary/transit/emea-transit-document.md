# Emea Transit Document

The emea transit document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea transit document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |

Owner: Claims team.
