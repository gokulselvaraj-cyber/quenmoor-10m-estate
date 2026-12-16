# Levant Broker Certificate

The levant broker certificate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant broker certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
