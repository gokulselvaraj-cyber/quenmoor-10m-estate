# Baltic Cargo Accumulation

The nightly batch picks up open baltic cargo accumulation records and carries them into the bordereau extract.
Finance reconciles the baltic cargo accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
