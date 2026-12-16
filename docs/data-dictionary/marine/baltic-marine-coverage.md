# Baltic Marine Coverage

Finance reconciles the baltic marine coverage totals against the ledger at the end of each period.
Every change to a baltic marine coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Finance team.
