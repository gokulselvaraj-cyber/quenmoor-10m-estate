# Nordic Offshore Referral

The nightly batch picks up open nordic offshore referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic offshore referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| currency code | code | 3 |
| deductible amount | dec | 15 |

Owner: Operations team.
