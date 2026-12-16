# Marine Vessel

Finance reconciles the marine vessel totals against the ledger at the end of each period.
Every change to a marine vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| created by | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.
