# Amer1Storage Bordereau

Finance reconciles the amer1storage bordereau totals against the ledger at the end of each period.
The amer1storage bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| created by | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Finance team.
