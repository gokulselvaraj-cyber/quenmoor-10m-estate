# Fleet Voyage

The nightly batch picks up open fleet voyage records and carries them into the bordereau extract.
Every change to a fleet voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
