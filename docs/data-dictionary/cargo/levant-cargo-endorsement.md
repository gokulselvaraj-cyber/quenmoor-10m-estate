# Levant Cargo Endorsement

The levant cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The levant cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
