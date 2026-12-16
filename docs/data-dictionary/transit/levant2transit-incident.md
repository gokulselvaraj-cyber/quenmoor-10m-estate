# Levant2Transit Incident

Every change to a levant2transit incident is written to the audit table with the user id and a timestamp.
Every change to a levant2transit incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Operations team.
