# Iberia1Cargo Surveyor

Every change to a iberia1cargo surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1cargo surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| peril code | code | 4 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Underwriting team.
