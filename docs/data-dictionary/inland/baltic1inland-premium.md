# Baltic1Inland Premium

Every change to a baltic1inland premium is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1inland premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| contact email | str | 80 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Claims team.
