# Apac1Cargo Treaty

Every change to a apac1cargo treaty is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1cargo treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
