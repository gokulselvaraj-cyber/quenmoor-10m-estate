# Emea Liability Port

The emea liability port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea liability port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Claims team.
