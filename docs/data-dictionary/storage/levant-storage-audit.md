# Levant Storage Audit

The levant storage audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant storage audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
