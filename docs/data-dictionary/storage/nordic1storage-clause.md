# Nordic1Storage Clause

The nordic1storage clause is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1storage clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| line count | int | 5 |
| gross amount | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
