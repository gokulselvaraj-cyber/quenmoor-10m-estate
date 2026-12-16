# Baltic1Transit Coverage

Underwriting authority limits apply to the baltic1transit coverage; amounts above the limit go to a referral queue.
Every change to a baltic1transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| quantity | int | 9 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
