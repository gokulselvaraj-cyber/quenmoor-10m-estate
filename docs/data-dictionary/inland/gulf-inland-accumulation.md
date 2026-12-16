# Gulf Inland Accumulation

The nightly batch picks up open gulf inland accumulation records and carries them into the bordereau extract.
Finance reconciles the gulf inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |
| cargo class | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
