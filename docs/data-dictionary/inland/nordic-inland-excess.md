# Nordic Inland Excess

The nordic inland excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic inland excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
