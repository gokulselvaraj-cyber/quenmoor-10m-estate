# Baltic1Offshore Commission

Every change to a baltic1offshore commission is written to the audit table with the user id and a timestamp.
The baltic1offshore commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| priority | int | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
