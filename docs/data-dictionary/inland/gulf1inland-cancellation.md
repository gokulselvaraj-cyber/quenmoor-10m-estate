# Gulf1Inland Cancellation

The gulf1inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1inland cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Underwriting team.
