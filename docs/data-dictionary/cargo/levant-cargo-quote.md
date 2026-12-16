# Levant Cargo Quote

The levant cargo quote is created when the broker binds cover and is closed once the final settlement is posted.
The levant cargo quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| line count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
