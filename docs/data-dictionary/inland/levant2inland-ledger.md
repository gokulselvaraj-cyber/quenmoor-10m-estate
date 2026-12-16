# Levant2Inland Ledger

The levant2inland ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2inland ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Operations team.
