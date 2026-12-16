# Emea1Liability Warranty

Every change to a emea1liability warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1liability warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 16 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| currency code | code | 3 |
| net amount | dec | 15 |

Owner: Underwriting team.
