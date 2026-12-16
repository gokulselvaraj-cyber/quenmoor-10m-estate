# Amer Inland Insured

The nightly batch picks up open amer inland insured records and carries them into the bordereau extract.
Finance reconciles the amer inland insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Claims team.
