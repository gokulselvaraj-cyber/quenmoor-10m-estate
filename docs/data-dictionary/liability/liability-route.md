# Liability Route

Finance reconciles the liability route totals against the ledger at the end of each period.
Every change to a liability route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.
