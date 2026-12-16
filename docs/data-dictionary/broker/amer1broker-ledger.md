# Amer1Broker Ledger

The nightly batch picks up open amer1broker ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Operations team.
