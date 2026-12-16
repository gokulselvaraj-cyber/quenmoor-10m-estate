# Cargo Depot

Every change to a cargo depot is written to the audit table with the user id and a timestamp.
Every change to a cargo depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Finance team.
