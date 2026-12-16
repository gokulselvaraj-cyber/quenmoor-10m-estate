# Iberia1Liability Invoice

The iberia1liability invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1liability invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| line count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Reinsurance team.
