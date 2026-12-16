# Levant2Transit Allocation

The levant2transit allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2transit allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Underwriting team.
