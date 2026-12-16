# Levant Fleet Statement

Every change to a levant fleet statement is written to the audit table with the user id and a timestamp.
Every change to a levant fleet statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Finance team.
