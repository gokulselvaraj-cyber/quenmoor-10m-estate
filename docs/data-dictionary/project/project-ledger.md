# Project Ledger

Finance reconciles the project ledger totals against the ledger at the end of each period.
The project ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| cargo class | code | 4 |
| effective date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
