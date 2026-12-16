# Gulf1Fleet Settlement

The gulf1fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1fleet settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| created by | str | 12 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
