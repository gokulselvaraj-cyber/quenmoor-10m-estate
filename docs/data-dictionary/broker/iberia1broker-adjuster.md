# Iberia1Broker Adjuster

The iberia1broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1broker adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Underwriting team.
