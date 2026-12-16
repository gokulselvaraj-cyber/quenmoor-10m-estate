# Amer Liability Treaty

The nightly batch picks up open amer liability treaty records and carries them into the bordereau extract.
The amer liability treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| priority | int | 3 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
