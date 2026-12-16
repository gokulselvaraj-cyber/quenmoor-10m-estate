# Amer Inland Cancellation

The amer inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer inland cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |

Owner: Operations team.
