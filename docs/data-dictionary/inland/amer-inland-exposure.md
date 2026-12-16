# Amer Inland Exposure

The amer inland exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Reinsurance team.
