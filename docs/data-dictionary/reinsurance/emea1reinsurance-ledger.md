# Emea1Reinsurance Ledger

Underwriting authority limits apply to the emea1reinsurance ledger; amounts above the limit go to a referral queue.
Every change to a emea1reinsurance ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Underwriting team.
