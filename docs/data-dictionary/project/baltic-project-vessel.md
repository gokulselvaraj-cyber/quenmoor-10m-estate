# Baltic Project Vessel

The nightly batch picks up open baltic project vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic project vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Operations team.
