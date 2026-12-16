# Nordic Transit Container

Every change to a nordic transit container is written to the audit table with the user id and a timestamp.
Every change to a nordic transit container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Operations team.
