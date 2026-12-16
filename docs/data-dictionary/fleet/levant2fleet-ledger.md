# Levant2Fleet Ledger

Every change to a levant2fleet ledger is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2fleet ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| effective date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Finance team.
