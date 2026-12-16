# Iberia Hull Clause

Underwriting authority limits apply to the iberia hull clause; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia hull clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| updated ts | ts | 26 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Reinsurance team.
