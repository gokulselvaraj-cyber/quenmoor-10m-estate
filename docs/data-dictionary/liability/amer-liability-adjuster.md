# Amer Liability Adjuster

The amer liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer liability adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Finance team.
