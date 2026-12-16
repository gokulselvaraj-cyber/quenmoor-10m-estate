# Emea2Cargo Premium

Every change to a emea2cargo premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2cargo premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
