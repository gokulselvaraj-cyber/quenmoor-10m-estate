# Gulf Hull Insured

Every change to a gulf hull insured is written to the audit table with the user id and a timestamp.
The gulf hull insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Claims team.
