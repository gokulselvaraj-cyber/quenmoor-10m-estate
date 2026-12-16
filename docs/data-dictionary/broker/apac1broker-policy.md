# Apac1Broker Policy

The apac1broker policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1broker policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Operations team.
