# Emea2Project Binder

Finance reconciles the emea2project binder totals against the ledger at the end of each period.
The emea2project binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| status code | code | 3 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Underwriting team.
