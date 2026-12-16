# Baltic1Offshore Document

Every change to a baltic1offshore document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1offshore document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Operations team.
