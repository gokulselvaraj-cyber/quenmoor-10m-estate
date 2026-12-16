# Emea1Fleet Quote

Finance reconciles the emea1fleet quote totals against the ledger at the end of each period.
Every change to a emea1fleet quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |
| port of loading | str | 5 |
| created by | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
