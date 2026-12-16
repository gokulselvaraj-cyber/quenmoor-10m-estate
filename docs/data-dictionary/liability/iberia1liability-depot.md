# Iberia1Liability Depot

Underwriting authority limits apply to the iberia1liability depot; amounts above the limit go to a referral queue.
The iberia1liability depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Finance team.
