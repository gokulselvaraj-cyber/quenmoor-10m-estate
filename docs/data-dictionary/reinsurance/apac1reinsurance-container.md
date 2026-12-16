# Apac1Reinsurance Container

The apac1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1reinsurance container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |

Owner: Operations team.
