# Levant Project Insured

Underwriting authority limits apply to the levant project insured; amounts above the limit go to a referral queue.
The levant project insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 10 |
| priority | int | 3 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
