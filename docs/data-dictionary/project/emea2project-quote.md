# Emea2Project Quote

The emea2project quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2project quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 10 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Finance team.
