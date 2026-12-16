# Baltic1Hull Policy

Every change to a baltic1hull policy is written to the audit table with the user id and a timestamp.
The baltic1hull policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| container count | int | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Operations team.
