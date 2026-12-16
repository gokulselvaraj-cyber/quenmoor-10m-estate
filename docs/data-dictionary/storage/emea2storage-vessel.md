# Emea2Storage Vessel

The emea2storage vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2storage vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
