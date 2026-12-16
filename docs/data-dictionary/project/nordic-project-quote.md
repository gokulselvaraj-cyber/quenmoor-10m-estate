# Nordic Project Quote

Every change to a nordic project quote is written to the audit table with the user id and a timestamp.
The nordic project quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 16 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
