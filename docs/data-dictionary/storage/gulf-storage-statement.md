# Gulf Storage Statement

Every change to a gulf storage statement is written to the audit table with the user id and a timestamp.
Every change to a gulf storage statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
