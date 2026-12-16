# Nordic1Cargo Exposure

The nordic1cargo exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1cargo exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| contact email | str | 80 |

Owner: Underwriting team.
