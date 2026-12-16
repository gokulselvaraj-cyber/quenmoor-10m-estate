# Nordic Inland Hold

Every change to a nordic inland hold is written to the audit table with the user id and a timestamp.
Every change to a nordic inland hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Finance team.
