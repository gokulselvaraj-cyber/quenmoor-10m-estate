# Amer1Storage Vessel

The amer1storage vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1storage vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
