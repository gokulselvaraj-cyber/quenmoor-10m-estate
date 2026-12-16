# Amer1Cargo Certificate

The amer1cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1cargo certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| effective date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
