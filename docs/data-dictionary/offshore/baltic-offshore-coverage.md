# Baltic Offshore Coverage

Every change to a baltic offshore coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic offshore coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Reinsurance team.
