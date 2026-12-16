# Apac Broker Clause

Finance reconciles the apac broker clause totals against the ledger at the end of each period.
Every change to a apac broker clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Operations team.
