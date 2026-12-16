# Amer1Offshore Rate

The amer1offshore rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1offshore rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Finance team.
