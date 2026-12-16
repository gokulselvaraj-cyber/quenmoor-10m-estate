# Gulf Liability Instalment

The gulf liability instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf liability instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Underwriting team.
