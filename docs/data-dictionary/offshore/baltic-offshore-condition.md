# Baltic Offshore Condition

Finance reconciles the baltic offshore condition totals against the ledger at the end of each period.
The nightly batch picks up open baltic offshore condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Reinsurance team.
