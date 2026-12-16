# Baltic1Storage Container

Underwriting authority limits apply to the baltic1storage container; amounts above the limit go to a referral queue.
The baltic1storage container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Finance team.
