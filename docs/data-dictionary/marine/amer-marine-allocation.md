# Amer Marine Allocation

The amer marine allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer marine allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
