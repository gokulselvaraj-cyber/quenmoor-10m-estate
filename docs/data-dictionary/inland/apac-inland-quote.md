# Apac Inland Quote

Every change to a apac inland quote is written to the audit table with the user id and a timestamp.
The apac inland quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| broker ref | str | 14 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Operations team.
