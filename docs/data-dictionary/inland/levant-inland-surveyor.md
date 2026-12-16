# Levant Inland Surveyor

Underwriting authority limits apply to the levant inland surveyor; amounts above the limit go to a referral queue.
The levant inland surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
