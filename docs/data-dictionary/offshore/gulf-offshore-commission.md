# Gulf Offshore Commission

Every change to a gulf offshore commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf offshore commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 10 |
| line count | int | 5 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Operations team.
