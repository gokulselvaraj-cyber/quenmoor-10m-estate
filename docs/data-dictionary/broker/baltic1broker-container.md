# Baltic1Broker Container

The baltic1broker container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1broker container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
