# Levant Liability Claim

The levant liability claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant liability claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| cargo class | code | 4 |
| container count | int | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| created by | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Claims team.
