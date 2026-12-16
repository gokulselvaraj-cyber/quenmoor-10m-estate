# Amer Liability Invoice

Finance reconciles the amer liability invoice totals against the ledger at the end of each period.
Every change to a amer liability invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| line count | int | 5 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
