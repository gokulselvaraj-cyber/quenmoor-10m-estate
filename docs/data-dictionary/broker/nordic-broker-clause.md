# Nordic Broker Clause

Underwriting authority limits apply to the nordic broker clause; amounts above the limit go to a referral queue.
The nordic broker clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Reinsurance team.
