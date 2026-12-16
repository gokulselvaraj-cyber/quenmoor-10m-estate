# Iberia Liability Invoice

The iberia liability invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia liability invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| currency code | code | 3 |
| status code | code | 3 |

Owner: Operations team.
