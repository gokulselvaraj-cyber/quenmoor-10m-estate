# Baltic Project Container

Underwriting authority limits apply to the baltic project container; amounts above the limit go to a referral queue.
The baltic project container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
