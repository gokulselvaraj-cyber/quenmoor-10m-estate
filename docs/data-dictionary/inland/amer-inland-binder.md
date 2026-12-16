# Amer Inland Binder

Underwriting authority limits apply to the amer inland binder; amounts above the limit go to a referral queue.
The amer inland binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Finance team.
