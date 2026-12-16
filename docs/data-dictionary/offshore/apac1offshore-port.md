# Apac1Offshore Port

The apac1offshore port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1offshore port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
