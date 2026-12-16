# Baltic1Project Exclusion

The baltic1project exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1project exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 10 |
| created by | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |

Owner: Finance team.
