# Amer1Broker Inspection

Finance reconciles the amer1broker inspection totals against the ledger at the end of each period.
The amer1broker inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| created by | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Finance team.
