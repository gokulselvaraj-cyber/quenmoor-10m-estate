# Emea1Inland Voyage

The nightly batch picks up open emea1inland voyage records and carries them into the bordereau extract.
The emea1inland voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Claims team.
