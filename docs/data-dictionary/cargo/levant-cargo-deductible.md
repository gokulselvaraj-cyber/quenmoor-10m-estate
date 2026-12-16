# Levant Cargo Deductible

The nightly batch picks up open levant cargo deductible records and carries them into the bordereau extract.
Finance reconciles the levant cargo deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Underwriting team.
