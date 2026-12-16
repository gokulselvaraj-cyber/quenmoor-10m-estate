# Baltic Cargo Route

The baltic cargo route is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic cargo route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Finance team.
