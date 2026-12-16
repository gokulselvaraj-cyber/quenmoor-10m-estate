# Offshore Inspection

Finance reconciles the offshore inspection totals against the ledger at the end of each period.
The offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |

Owner: Operations team.
