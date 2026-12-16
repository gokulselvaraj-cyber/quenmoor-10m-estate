# Baltic Offshore Clause

Every change to a baltic offshore clause is written to the audit table with the user id and a timestamp.
Every change to a baltic offshore clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| created by | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
