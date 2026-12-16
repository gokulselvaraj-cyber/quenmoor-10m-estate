# Levant Transit Voyage

Every change to a levant transit voyage is written to the audit table with the user id and a timestamp.
Every change to a levant transit voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
