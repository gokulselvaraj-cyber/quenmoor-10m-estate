# Gulf1Broker Coverage

The nightly batch picks up open gulf1broker coverage records and carries them into the bordereau extract.
Finance reconciles the gulf1broker coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| priority | int | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
