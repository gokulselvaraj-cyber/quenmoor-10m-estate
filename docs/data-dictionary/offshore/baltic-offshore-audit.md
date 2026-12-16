# Baltic Offshore Audit

Finance reconciles the baltic offshore audit totals against the ledger at the end of each period.
The baltic offshore audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 10 |
| created by | str | 12 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| line count | int | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
