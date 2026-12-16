# Levant Hull Coverage

Finance reconciles the levant hull coverage totals against the ledger at the end of each period.
The levant hull coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Claims team.
