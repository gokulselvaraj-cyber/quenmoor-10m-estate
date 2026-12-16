# Iberia1Broker Currency

Underwriting authority limits apply to the iberia1broker currency; amounts above the limit go to a referral queue.
The iberia1broker currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
