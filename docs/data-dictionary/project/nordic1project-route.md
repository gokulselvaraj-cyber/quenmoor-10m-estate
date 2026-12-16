# Nordic1Project Route

The nordic1project route is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1project route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.
