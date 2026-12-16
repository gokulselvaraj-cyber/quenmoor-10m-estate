# Amer1Offshore Endorsement

Finance reconciles the amer1offshore endorsement totals against the ledger at the end of each period.
The amer1offshore endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
