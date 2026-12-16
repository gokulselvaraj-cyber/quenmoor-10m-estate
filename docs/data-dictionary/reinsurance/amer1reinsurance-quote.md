# Amer1Reinsurance Quote

Finance reconciles the amer1reinsurance quote totals against the ledger at the end of each period.
The amer1reinsurance quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| priority | int | 3 |

Owner: Reinsurance team.
