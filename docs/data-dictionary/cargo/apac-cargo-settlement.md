# Apac Cargo Settlement

Every change to a apac cargo settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac cargo settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| line count | int | 5 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Claims team.
