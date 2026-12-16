# Levant2Transit Certificate

Every change to a levant2transit certificate is written to the audit table with the user id and a timestamp.
Every change to a levant2transit certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| container count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Claims team.
