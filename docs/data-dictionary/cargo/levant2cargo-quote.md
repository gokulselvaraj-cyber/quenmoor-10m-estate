# Levant2Cargo Quote

Every change to a levant2cargo quote is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2cargo quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
