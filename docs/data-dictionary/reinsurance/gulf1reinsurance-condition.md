# Gulf1Reinsurance Condition

Finance reconciles the gulf1reinsurance condition totals against the ledger at the end of each period.
The nightly batch picks up open gulf1reinsurance condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Operations team.
