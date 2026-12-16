# Levant2Marine Limit

Finance reconciles the levant2marine limit totals against the ledger at the end of each period.
The levant2marine limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
