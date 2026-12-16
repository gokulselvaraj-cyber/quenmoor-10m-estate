# Nordic1Project Exposure

Underwriting authority limits apply to the nordic1project exposure; amounts above the limit go to a referral queue.
The nordic1project exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| effective date | date | 8 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
