# Amer Reinsurance Audit

The nightly batch picks up open amer reinsurance audit records and carries them into the bordereau extract.
Finance reconciles the amer reinsurance audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Claims team.
