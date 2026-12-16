# Nordic Project Policy

Finance reconciles the nordic project policy totals against the ledger at the end of each period.
Every change to a nordic project policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| peril code | code | 4 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
