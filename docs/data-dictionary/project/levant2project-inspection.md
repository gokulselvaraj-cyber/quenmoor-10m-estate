# Levant2Project Inspection

Every change to a levant2project inspection is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2project inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| container count | int | 5 |
| lien flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
