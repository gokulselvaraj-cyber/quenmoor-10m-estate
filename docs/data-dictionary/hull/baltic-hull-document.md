# Baltic Hull Document

The baltic hull document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic hull document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| container count | int | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Claims team.
