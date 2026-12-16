# Amer1Project Ledger

The nightly batch picks up open amer1project ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1project ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
