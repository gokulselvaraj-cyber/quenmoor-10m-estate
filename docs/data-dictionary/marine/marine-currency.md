# Marine Currency

The nightly batch picks up open marine currency records and carries them into the bordereau extract.
Finance reconciles the marine currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| line count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Claims team.
