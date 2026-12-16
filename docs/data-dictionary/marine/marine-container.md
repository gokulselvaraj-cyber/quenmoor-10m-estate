# Marine Container

Finance reconciles the marine container totals against the ledger at the end of each period.
Every change to a marine container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Underwriting team.
