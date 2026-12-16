# Gulf Cargo Allocation

The gulf cargo allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Claims team.
