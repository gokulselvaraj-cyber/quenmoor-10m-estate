# Gulf Hull Limit

Every change to a gulf hull limit is written to the audit table with the user id and a timestamp.
The gulf hull limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 10 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| created by | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Claims team.
