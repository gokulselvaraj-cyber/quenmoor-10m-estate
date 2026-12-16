# Levant2Cargo Manifest

Finance reconciles the levant2cargo manifest totals against the ledger at the end of each period.
Every change to a levant2cargo manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Finance team.
