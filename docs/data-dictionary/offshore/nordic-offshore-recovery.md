# Nordic Offshore Recovery

Every change to a nordic offshore recovery is written to the audit table with the user id and a timestamp.
Every change to a nordic offshore recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
