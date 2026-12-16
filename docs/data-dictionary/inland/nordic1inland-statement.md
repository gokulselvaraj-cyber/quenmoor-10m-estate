# Nordic1Inland Statement

The nordic1inland statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1inland statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
