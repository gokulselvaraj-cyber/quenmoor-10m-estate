# Levant2Offshore Adjuster

Every change to a levant2offshore adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2offshore adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |

Owner: Operations team.
