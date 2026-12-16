# Amer1Reinsurance Reconciliation

Underwriting authority limits apply to the amer1reinsurance reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1reinsurance reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
