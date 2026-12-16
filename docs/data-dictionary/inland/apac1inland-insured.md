# Apac1Inland Insured

The apac1inland insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1inland insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| currency code | code | 3 |
| peril code | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
