# Baltic1Liability Port

Every change to a baltic1liability port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1liability port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Operations team.
