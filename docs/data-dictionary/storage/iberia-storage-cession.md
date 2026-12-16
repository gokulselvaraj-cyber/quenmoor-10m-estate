# Iberia Storage Cession

The iberia storage cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia storage cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 16 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
