# Offshore Port

The offshore port is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a offshore port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Underwriting team.
