# Gulf Reinsurance Allocation

The gulf reinsurance allocation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf reinsurance allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
