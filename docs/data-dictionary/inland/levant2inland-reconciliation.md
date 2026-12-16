# Levant2Inland Reconciliation

The levant2inland reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2inland reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
