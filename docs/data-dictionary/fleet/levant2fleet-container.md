# Levant2Fleet Container

Every change to a levant2fleet container is written to the audit table with the user id and a timestamp.
Every change to a levant2fleet container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| port of loading | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
