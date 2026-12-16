# Emea1Project Reconciliation

Underwriting authority limits apply to the emea1project reconciliation; amounts above the limit go to a referral queue.
Every change to a emea1project reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Reinsurance team.
