# Nordic1Hull Voyage

Every change to a nordic1hull voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1hull voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Operations team.
