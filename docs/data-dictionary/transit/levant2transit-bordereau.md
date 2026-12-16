# Levant2Transit Bordereau

Every change to a levant2transit bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2transit bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| status code | code | 3 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
