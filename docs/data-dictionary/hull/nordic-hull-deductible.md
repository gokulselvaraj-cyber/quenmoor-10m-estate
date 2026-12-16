# Nordic Hull Deductible

Underwriting authority limits apply to the nordic hull deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic hull deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Claims team.
