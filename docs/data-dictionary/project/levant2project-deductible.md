# Levant2Project Deductible

Finance reconciles the levant2project deductible totals against the ledger at the end of each period.
Every change to a levant2project deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Operations team.
