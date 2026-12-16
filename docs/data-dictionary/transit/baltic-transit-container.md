# Baltic Transit Container

The baltic transit container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic transit container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
