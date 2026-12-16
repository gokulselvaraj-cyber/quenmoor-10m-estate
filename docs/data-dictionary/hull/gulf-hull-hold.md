# Gulf Hull Hold

Every change to a gulf hull hold is written to the audit table with the user id and a timestamp.
The gulf hull hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 10 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Claims team.
