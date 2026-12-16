# Gulf1Liability Policy

Every change to a gulf1liability policy is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1liability policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Finance team.
