# Emea2Storage Voyage

Finance reconciles the emea2storage voyage totals against the ledger at the end of each period.
The emea2storage voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| created by | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Claims team.
