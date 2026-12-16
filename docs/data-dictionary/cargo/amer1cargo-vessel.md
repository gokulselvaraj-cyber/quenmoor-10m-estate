# Amer1Cargo Vessel

The amer1cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1cargo vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Underwriting team.
