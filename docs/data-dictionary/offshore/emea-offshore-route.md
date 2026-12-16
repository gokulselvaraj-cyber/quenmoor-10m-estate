# Emea Offshore Route

The emea offshore route is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea offshore route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| cargo class | code | 4 |

Owner: Reinsurance team.
