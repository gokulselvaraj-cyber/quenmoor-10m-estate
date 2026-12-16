# Baltic Transit Warranty

The baltic transit warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic transit warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
