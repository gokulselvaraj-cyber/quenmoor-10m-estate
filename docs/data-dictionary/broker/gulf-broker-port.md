# Gulf Broker Port

Finance reconciles the gulf broker port totals against the ledger at the end of each period.
The nightly batch picks up open gulf broker port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| peril code | code | 4 |
| line count | int | 5 |

Owner: Operations team.
