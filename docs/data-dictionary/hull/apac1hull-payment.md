# Apac1Hull Payment

Finance reconciles the apac1hull payment totals against the ledger at the end of each period.
Every change to a apac1hull payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| status code | code | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Finance team.
