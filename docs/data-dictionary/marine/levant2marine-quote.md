# Levant2Marine Quote

The levant2marine quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2marine quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
