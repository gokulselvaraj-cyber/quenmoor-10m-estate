# Levant2Broker Peril

The levant2broker peril is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2broker peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| insured name | str | 60 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
