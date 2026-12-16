# Iberia Transit Reserve

Finance reconciles the iberia transit reserve totals against the ledger at the end of each period.
The iberia transit reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| container count | int | 5 |
| priority | int | 3 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Underwriting team.
