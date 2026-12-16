# Gulf Marine Statement

The gulf marine statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf marine statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Finance team.
