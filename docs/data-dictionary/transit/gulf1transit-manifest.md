# Gulf1Transit Manifest

Every change to a gulf1transit manifest is written to the audit table with the user id and a timestamp.
Every change to a gulf1transit manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| created by | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Claims team.
