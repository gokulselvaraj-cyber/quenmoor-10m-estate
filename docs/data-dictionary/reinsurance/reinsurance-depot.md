# Reinsurance Depot

Finance reconciles the reinsurance depot totals against the ledger at the end of each period.
The reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Reinsurance team.
