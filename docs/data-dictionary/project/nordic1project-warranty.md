# Nordic1Project Warranty

Finance reconciles the nordic1project warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1project warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Finance team.
