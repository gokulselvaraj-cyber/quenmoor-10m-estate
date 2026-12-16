# Transit Peril

The transit peril is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the transit peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| priority | int | 3 |
| cargo class | code | 4 |
| insured name | str | 60 |

Owner: Finance team.
