# Apac Reinsurance Exclusion

Finance reconciles the apac reinsurance exclusion totals against the ledger at the end of each period.
The nightly batch picks up open apac reinsurance exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| peril code | code | 4 |
| created by | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
