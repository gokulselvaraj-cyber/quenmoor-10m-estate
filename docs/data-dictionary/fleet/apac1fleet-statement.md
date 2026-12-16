# Apac1Fleet Statement

Finance reconciles the apac1fleet statement totals against the ledger at the end of each period.
Every change to a apac1fleet statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| priority | int | 3 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Claims team.
