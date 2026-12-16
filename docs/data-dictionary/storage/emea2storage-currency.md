# Emea2Storage Currency

Finance reconciles the emea2storage currency totals against the ledger at the end of each period.
Every change to a emea2storage currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| expiry date | date | 8 |

Owner: Finance team.
