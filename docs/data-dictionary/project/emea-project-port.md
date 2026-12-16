# Emea Project Port

Every change to a emea project port is written to the audit table with the user id and a timestamp.
Every change to a emea project port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| country code | code | 2 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Claims team.
