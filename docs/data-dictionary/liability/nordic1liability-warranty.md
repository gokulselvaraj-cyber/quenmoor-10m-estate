# Nordic1Liability Warranty

Finance reconciles the nordic1liability warranty totals against the ledger at the end of each period.
Every change to a nordic1liability warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| peril code | code | 4 |
| line count | int | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Underwriting team.
