# Gulf Broker Container

The gulf broker container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf broker container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Finance team.
