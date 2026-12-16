# Iberia Project Document

The iberia project document is created when the broker binds cover and is closed once the final settlement is posted.
The iberia project document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
