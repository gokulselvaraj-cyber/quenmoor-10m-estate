# Gulf1Project Retrocession

Every change to a gulf1project retrocession is written to the audit table with the user id and a timestamp.
The gulf1project retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Operations team.
