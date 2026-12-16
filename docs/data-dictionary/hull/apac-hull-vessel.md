# Apac Hull Vessel

Every change to a apac hull vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the apac hull vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| status code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Finance team.
