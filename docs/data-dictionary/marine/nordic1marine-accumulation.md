# Nordic1Marine Accumulation

Every change to a nordic1marine accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1marine accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Operations team.
