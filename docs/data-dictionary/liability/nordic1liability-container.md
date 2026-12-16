# Nordic1Liability Container

The nordic1liability container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1liability container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| peril code | code | 4 |
| priority | int | 3 |
| status code | code | 3 |
| cargo class | code | 4 |
| created by | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Finance team.
