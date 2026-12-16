# Levant Liability Quote

Every change to a levant liability quote is written to the audit table with the user id and a timestamp.
Finance reconciles the levant liability quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
