# Iberia Project Insured

Underwriting authority limits apply to the iberia project insured; amounts above the limit go to a referral queue.
The iberia project insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 10 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Operations team.
