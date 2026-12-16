# Gulf Storage Hold

Every change to a gulf storage hold is written to the audit table with the user id and a timestamp.
The gulf storage hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Claims team.
