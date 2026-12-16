# Apac1Project Referral

Underwriting authority limits apply to the apac1project referral; amounts above the limit go to a referral queue.
The apac1project referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Operations team.
