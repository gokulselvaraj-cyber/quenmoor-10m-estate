# Levant Hull Accumulation

The levant hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant hull accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
