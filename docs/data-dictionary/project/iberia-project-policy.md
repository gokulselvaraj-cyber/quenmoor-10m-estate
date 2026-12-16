# Iberia Project Policy

Every change to a iberia project policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia project policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| container count | int | 5 |

Owner: Operations team.
