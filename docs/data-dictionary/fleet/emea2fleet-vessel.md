# Emea2Fleet Vessel

Every change to a emea2fleet vessel is written to the audit table with the user id and a timestamp.
Every change to a emea2fleet vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Finance team.
