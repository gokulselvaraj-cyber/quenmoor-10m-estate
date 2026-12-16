# Amer Liability Port

The amer liability port is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer liability port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Operations team.
