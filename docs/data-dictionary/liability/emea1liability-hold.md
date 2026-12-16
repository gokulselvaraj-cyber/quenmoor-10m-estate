# Emea1Liability Hold

Every change to a emea1liability hold is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1liability hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| remarks | str | 120 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Finance team.
