# Iberia Liability Depot

Underwriting authority limits apply to the iberia liability depot; amounts above the limit go to a referral queue.
The iberia liability depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| status code | code | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
