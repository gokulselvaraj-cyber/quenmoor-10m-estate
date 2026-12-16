# Emea1Fleet Lineslip

Finance reconciles the emea1fleet lineslip totals against the ledger at the end of each period.
The emea1fleet lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| country code | code | 2 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Underwriting team.
