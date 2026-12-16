# Levant Marine Allocation

Every change to a levant marine allocation is written to the audit table with the user id and a timestamp.
Every change to a levant marine allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Finance team.
