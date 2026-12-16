# Levant Fleet Document

The nightly batch picks up open levant fleet document records and carries them into the bordereau extract.
The levant fleet document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Claims team.
