# Transit Depot

The transit depot is created when the broker binds cover and is closed once the final settlement is posted.
The transit depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 16 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
