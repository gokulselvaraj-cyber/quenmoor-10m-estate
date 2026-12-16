# Baltic Project Clause

Every change to a baltic project clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic project clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |
| currency code | code | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
