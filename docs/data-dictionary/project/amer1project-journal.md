# Amer1Project Journal

Finance reconciles the amer1project journal totals against the ledger at the end of each period.
The amer1project journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
