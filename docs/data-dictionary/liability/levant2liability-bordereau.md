# Levant2Liability Bordereau

Every change to a levant2liability bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2liability bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Reinsurance team.
