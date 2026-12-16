# Levant Cargo Clause

The levant cargo clause is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant cargo clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
