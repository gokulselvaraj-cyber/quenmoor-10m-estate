# Amer1Offshore Reconciliation

The nightly batch picks up open amer1offshore reconciliation records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| insured name | str | 60 |
| quantity | int | 9 |
| container count | int | 5 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Reinsurance team.
