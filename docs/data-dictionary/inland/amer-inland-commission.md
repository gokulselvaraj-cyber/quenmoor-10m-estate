# Amer Inland Commission

Finance reconciles the amer inland commission totals against the ledger at the end of each period.
The nightly batch picks up open amer inland commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Reinsurance team.
