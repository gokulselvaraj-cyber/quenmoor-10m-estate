# Levant Fleet Settlement

Finance reconciles the levant fleet settlement totals against the ledger at the end of each period.
Every change to a levant fleet settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Operations team.
