# Gulf Cargo Payment

The gulf cargo payment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 12 |
| vessel name | str | 40 |
| contact email | str | 80 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Reinsurance team.
