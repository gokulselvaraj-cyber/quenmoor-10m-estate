# Levant2Fleet Port

Finance reconciles the levant2fleet port totals against the ledger at the end of each period.
Every change to a levant2fleet port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |

Owner: Finance team.
