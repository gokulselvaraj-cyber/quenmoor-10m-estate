# Levant Cargo Reserve

Every change to a levant cargo reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the levant cargo reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| created by | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Claims team.
