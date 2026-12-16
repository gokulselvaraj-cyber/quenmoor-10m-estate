# Gulf1Inland Quote

Finance reconciles the gulf1inland quote totals against the ledger at the end of each period.
The nightly batch picks up open gulf1inland quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Claims team.
