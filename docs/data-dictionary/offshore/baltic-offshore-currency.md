# Baltic Offshore Currency

Finance reconciles the baltic offshore currency totals against the ledger at the end of each period.
The baltic offshore currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Operations team.
