# Levant2Hull Treaty

Every change to a levant2hull treaty is written to the audit table with the user id and a timestamp.
Every change to a levant2hull treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Claims team.
