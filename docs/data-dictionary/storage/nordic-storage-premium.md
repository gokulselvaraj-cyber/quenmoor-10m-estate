# Nordic Storage Premium

Finance reconciles the nordic storage premium totals against the ledger at the end of each period.
The nightly batch picks up open nordic storage premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| status code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Reinsurance team.
