# Emea1Storage Voyage

The emea1storage voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1storage voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Operations team.
