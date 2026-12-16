# Apac1Offshore Deductible

Every change to a apac1offshore deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1offshore deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Underwriting team.
