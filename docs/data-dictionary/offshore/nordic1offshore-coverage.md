# Nordic1Offshore Coverage

Underwriting authority limits apply to the nordic1offshore coverage; amounts above the limit go to a referral queue.
Every change to a nordic1offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| container count | int | 5 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Operations team.
