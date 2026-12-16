# Gulf Marine Container

The gulf marine container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf marine container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Claims team.
