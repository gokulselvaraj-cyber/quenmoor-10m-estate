# Iberia Liability Container

Underwriting authority limits apply to the iberia liability container; amounts above the limit go to a referral queue.
The iberia liability container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| country code | code | 2 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Finance team.
