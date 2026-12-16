# Gulf Offshore Statement

Every change to a gulf offshore statement is written to the audit table with the user id and a timestamp.
Every change to a gulf offshore statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Operations team.
