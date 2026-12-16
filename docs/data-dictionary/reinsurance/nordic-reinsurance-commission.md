# Nordic Reinsurance Commission

The nordic reinsurance commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic reinsurance commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
