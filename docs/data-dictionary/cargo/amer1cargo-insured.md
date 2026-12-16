# Amer1Cargo Insured

The amer1cargo insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1cargo insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
