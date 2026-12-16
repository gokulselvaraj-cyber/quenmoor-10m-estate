# Baltic Cargo Manifest

The nightly batch picks up open baltic cargo manifest records and carries them into the bordereau extract.
Finance reconciles the baltic cargo manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Reinsurance team.
