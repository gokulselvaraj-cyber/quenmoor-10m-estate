# Nordic Transit Clause

Underwriting authority limits apply to the nordic transit clause; amounts above the limit go to a referral queue.
Every change to a nordic transit clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Claims team.
