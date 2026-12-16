# Apac1Storage Excess

Underwriting authority limits apply to the apac1storage excess; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1storage excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.
