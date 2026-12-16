# Reinsurance Container

The reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the reinsurance container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
