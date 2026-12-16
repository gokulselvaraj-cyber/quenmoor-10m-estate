# Nordic Fleet Excess

Every change to a nordic fleet excess is written to the audit table with the user id and a timestamp.
Every change to a nordic fleet excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
