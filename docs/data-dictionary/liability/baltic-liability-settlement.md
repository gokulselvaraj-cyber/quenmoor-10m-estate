# Baltic Liability Settlement

The baltic liability settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |

Owner: Claims team.
