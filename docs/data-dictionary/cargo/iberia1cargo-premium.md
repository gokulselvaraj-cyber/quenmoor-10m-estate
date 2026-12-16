# Iberia1Cargo Premium

Underwriting authority limits apply to the iberia1cargo premium; amounts above the limit go to a referral queue.
The iberia1cargo premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
