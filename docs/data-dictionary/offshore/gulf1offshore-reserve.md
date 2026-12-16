# Gulf1Offshore Reserve

The gulf1offshore reserve is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1offshore reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 10 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |
| status code | code | 3 |
| net amount | dec | 15 |

Owner: Claims team.
