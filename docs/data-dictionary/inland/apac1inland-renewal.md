# Apac1Inland Renewal

Every change to a apac1inland renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1inland renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| status code | code | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
