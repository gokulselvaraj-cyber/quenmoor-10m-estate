# Baltic1Offshore Binder

Every change to a baltic1offshore binder is written to the audit table with the user id and a timestamp.
Every change to a baltic1offshore binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 16 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Operations team.
