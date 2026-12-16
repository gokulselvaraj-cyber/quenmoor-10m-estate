# Levant2Offshore Incident

The levant2offshore incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2offshore incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
