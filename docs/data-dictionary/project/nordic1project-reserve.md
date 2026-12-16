# Nordic1Project Reserve

Finance reconciles the nordic1project reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1project reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Underwriting team.
