# Levant Inland Instalment

Every change to a levant inland instalment is written to the audit table with the user id and a timestamp.
Finance reconciles the levant inland instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
