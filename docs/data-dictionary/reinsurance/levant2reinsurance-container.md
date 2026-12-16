# Levant2Reinsurance Container

Underwriting authority limits apply to the levant2reinsurance container; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2reinsurance container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
