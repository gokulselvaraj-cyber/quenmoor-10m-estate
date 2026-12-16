# Emea2Transit Quote

Every change to a emea2transit quote is written to the audit table with the user id and a timestamp.
The emea2transit quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| priority | int | 3 |
| currency code | code | 3 |
| broker ref | str | 14 |
| created by | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
