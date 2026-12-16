# Baltic Fleet Endorsement

The baltic fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic fleet endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
