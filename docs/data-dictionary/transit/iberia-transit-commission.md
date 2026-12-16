# Iberia Transit Commission

The iberia transit commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia transit commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 10 |
| priority | int | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
