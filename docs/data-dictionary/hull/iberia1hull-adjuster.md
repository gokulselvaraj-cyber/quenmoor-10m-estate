# Iberia1Hull Adjuster

The nightly batch picks up open iberia1hull adjuster records and carries them into the bordereau extract.
Every change to a iberia1hull adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| expiry date | date | 8 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Operations team.
