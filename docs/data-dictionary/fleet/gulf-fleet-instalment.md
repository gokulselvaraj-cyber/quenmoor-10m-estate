# Gulf Fleet Instalment

Finance reconciles the gulf fleet instalment totals against the ledger at the end of each period.
The gulf fleet instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Finance team.
