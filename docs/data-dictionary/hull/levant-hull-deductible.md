# Levant Hull Deductible

Every change to a levant hull deductible is written to the audit table with the user id and a timestamp.
The levant hull deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Claims team.
