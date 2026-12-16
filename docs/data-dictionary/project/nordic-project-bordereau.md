# Nordic Project Bordereau

Underwriting authority limits apply to the nordic project bordereau; amounts above the limit go to a referral queue.
The nordic project bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Reinsurance team.
