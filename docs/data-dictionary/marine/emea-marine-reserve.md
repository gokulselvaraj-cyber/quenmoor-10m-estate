# Emea Marine Reserve

The nightly batch picks up open emea marine reserve records and carries them into the bordereau extract.
The emea marine reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Claims team.
