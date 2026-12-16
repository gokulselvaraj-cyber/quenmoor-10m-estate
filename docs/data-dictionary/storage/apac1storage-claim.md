# Apac1Storage Claim

Underwriting authority limits apply to the apac1storage claim; amounts above the limit go to a referral queue.
The apac1storage claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| quantity | int | 9 |
| net amount | dec | 15 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
