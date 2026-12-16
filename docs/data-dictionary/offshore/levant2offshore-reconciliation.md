# Levant2Offshore Reconciliation

Every change to a levant2offshore reconciliation is written to the audit table with the user id and a timestamp.
Every change to a levant2offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
