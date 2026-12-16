# Iberia Cargo Route

Finance reconciles the iberia cargo route totals against the ledger at the end of each period.
The nightly batch picks up open iberia cargo route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Operations team.
