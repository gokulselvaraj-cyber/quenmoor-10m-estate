# Emea Fleet Port

Every change to a emea fleet port is written to the audit table with the user id and a timestamp.
The emea fleet port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |

Owner: Claims team.
