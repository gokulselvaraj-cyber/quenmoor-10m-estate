# Gulf Hull Tariff

Every change to a gulf hull tariff is written to the audit table with the user id and a timestamp.
The gulf hull tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Claims team.
