# Nordic1Hull Audit

Underwriting authority limits apply to the nordic1hull audit; amounts above the limit go to a referral queue.
The nordic1hull audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| remarks | str | 120 |
| container count | int | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
