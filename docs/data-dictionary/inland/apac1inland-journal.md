# Apac1Inland Journal

Every change to a apac1inland journal is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1inland journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| remarks | str | 120 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Underwriting team.
