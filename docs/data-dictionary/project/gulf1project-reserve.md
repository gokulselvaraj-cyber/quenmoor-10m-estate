# Gulf1Project Reserve

Finance reconciles the gulf1project reserve totals against the ledger at the end of each period.
Every change to a gulf1project reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
