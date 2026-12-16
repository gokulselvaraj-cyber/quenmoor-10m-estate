# Nordic1Marine Endorsement

The nordic1marine endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1marine endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| created by | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
