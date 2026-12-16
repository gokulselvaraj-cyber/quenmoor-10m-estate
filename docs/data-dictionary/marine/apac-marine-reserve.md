# Apac Marine Reserve

Underwriting authority limits apply to the apac marine reserve; amounts above the limit go to a referral queue.
The apac marine reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Finance team.
