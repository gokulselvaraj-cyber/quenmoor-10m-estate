# Nordic Inland Vessel

Every change to a nordic inland vessel is written to the audit table with the user id and a timestamp.
The nordic inland vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
