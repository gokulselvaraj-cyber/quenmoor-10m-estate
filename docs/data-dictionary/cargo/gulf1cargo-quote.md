# Gulf1Cargo Quote

Underwriting authority limits apply to the gulf1cargo quote; amounts above the limit go to a referral queue.
The gulf1cargo quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| quantity | int | 9 |
| container count | int | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Finance team.
