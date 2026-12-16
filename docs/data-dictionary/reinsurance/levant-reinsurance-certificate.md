# Levant Reinsurance Certificate

Underwriting authority limits apply to the levant reinsurance certificate; amounts above the limit go to a referral queue.
The levant reinsurance certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
