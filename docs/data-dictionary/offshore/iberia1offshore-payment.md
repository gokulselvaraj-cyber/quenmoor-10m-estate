# Iberia1Offshore Payment

The iberia1offshore payment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1offshore payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| peril code | code | 4 |
| created by | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |

Owner: Operations team.
