# Iberia Broker Insured

Underwriting authority limits apply to the iberia broker insured; amounts above the limit go to a referral queue.
The iberia broker insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| cargo class | code | 4 |
| peril code | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
