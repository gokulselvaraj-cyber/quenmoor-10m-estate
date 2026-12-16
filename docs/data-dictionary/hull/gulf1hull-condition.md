# Gulf1Hull Condition

Every change to a gulf1hull condition is written to the audit table with the user id and a timestamp.
Every change to a gulf1hull condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| vessel name | str | 40 |
| priority | int | 3 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
