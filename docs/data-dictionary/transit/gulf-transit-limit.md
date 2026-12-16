# Gulf Transit Limit

Every change to a gulf transit limit is written to the audit table with the user id and a timestamp.
The gulf transit limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Claims team.
