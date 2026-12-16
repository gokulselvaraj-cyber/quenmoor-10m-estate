# Baltic Liability Excess

Finance reconciles the baltic liability excess totals against the ledger at the end of each period.
Every change to a baltic liability excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Operations team.
