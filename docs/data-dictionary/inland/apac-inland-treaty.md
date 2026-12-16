# Apac Inland Treaty

Every change to a apac inland treaty is written to the audit table with the user id and a timestamp.
Finance reconciles the apac inland treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
