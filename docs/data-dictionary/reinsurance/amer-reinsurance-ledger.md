# Amer Reinsurance Ledger

The nightly batch picks up open amer reinsurance ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer reinsurance ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 12 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Reinsurance team.
