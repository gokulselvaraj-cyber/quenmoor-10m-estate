# Nordic1Marine Statement

Every change to a nordic1marine statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1marine statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| container count | int | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| currency code | code | 3 |

Owner: Underwriting team.
