# Emea2Marine Port

Every change to a emea2marine port is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| quantity | int | 9 |

Owner: Finance team.
