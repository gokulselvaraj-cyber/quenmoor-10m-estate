# Apac Offshore Ledger

Every change to a apac offshore ledger is written to the audit table with the user id and a timestamp.
Finance reconciles the apac offshore ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 16 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Finance team.
