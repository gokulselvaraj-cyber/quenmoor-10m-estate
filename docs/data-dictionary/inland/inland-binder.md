# Inland Binder

Finance reconciles the inland binder totals against the ledger at the end of each period.
The nightly batch picks up open inland binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
