# Amer Reinsurance Binder

Underwriting authority limits apply to the amer reinsurance binder; amounts above the limit go to a referral queue.
Finance reconciles the amer reinsurance binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Underwriting team.
