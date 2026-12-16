# Fleet Deductible

Every change to a fleet deductible is written to the audit table with the user id and a timestamp.
Every change to a fleet deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| line count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
