# Amer Project Statement

Finance reconciles the amer project statement totals against the ledger at the end of each period.
The amer project statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Underwriting team.
