# Nordic Liability Adjuster

The nightly batch picks up open nordic liability adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic liability adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| country code | code | 2 |
| net amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Reinsurance team.
