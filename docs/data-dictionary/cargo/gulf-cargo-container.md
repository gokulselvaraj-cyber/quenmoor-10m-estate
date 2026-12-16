# Gulf Cargo Container

The gulf cargo container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf cargo container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
