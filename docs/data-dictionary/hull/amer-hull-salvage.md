# Amer Hull Salvage

The amer hull salvage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer hull salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |
| container count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
