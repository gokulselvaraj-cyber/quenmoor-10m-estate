# Levant2Hull Currency

Every change to a levant2hull currency is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2hull currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
