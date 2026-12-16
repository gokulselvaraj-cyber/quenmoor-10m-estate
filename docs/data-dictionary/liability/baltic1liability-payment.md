# Baltic1Liability Payment

The baltic1liability payment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1liability payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| container count | int | 5 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.
