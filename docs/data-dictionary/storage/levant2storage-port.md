# Levant2Storage Port

The levant2storage port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2storage port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Operations team.
