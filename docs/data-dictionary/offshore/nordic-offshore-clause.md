# Nordic Offshore Clause

The nordic offshore clause is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic offshore clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| effective date | date | 8 |

Owner: Operations team.
