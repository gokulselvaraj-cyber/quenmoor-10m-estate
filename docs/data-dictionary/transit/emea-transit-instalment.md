# Emea Transit Instalment

The emea transit instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea transit instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| created by | str | 12 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Claims team.
