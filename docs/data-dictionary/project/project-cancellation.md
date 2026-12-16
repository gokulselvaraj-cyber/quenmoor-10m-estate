# Project Cancellation

Every change to a project cancellation is written to the audit table with the user id and a timestamp.
Every change to a project cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Operations team.
