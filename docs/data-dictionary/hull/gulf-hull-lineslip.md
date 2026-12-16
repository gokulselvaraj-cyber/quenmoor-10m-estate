# Gulf Hull Lineslip

Every change to a gulf hull lineslip is written to the audit table with the user id and a timestamp.
Every change to a gulf hull lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Underwriting team.
