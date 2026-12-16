# Baltic1Fleet Port

Every change to a baltic1fleet port is written to the audit table with the user id and a timestamp.
Every change to a baltic1fleet port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
