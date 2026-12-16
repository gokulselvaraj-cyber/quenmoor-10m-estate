# Emea1Project Lineslip

Finance reconciles the emea1project lineslip totals against the ledger at the end of each period.
Every change to a emea1project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| status code | code | 3 |
| broker ref | str | 14 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Finance team.
