# Amer1Hull Document

The amer1hull document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1hull document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
