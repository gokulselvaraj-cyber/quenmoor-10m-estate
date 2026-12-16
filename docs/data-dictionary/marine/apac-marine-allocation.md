# Apac Marine Allocation

The apac marine allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac marine allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
