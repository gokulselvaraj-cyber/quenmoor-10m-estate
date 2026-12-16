# Liability Surveyor

Every change to a liability surveyor is written to the audit table with the user id and a timestamp.
Every change to a liability surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Claims team.
