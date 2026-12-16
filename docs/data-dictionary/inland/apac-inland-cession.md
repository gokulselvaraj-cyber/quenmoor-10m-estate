# Apac Inland Cession

Every change to a apac inland cession is written to the audit table with the user id and a timestamp.
Finance reconciles the apac inland cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| status code | code | 3 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Operations team.
