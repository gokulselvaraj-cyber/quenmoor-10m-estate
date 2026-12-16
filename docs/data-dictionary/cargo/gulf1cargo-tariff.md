# Gulf1Cargo Tariff

Finance reconciles the gulf1cargo tariff totals against the ledger at the end of each period.
The nightly batch picks up open gulf1cargo tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |
| remarks | str | 120 |
| currency code | code | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
