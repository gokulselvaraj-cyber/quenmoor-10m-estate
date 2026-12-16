# Project Exclusion

The project exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the project exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
