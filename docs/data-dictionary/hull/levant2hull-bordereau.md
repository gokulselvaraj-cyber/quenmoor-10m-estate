# Levant2Hull Bordereau

Every change to a levant2hull bordereau is written to the audit table with the user id and a timestamp.
Every change to a levant2hull bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
