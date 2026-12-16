# Gulf Cargo Reserve

The nightly batch picks up open gulf cargo reserve records and carries them into the bordereau extract.
Finance reconciles the gulf cargo reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| remarks | str | 120 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
