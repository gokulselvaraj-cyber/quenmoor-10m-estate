# Gulf1Storage Statement

Every change to a gulf1storage statement is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1storage statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Finance team.
