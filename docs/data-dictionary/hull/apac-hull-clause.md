# Apac Hull Clause

Underwriting authority limits apply to the apac hull clause; amounts above the limit go to a referral queue.
The apac hull clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Operations team.
