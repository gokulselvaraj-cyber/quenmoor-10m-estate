# Iberia1Inland Container

Underwriting authority limits apply to the iberia1inland container; amounts above the limit go to a referral queue.
The iberia1inland container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| container count | int | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
