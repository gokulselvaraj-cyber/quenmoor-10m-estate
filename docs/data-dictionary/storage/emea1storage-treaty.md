# Emea1Storage Treaty

The emea1storage treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1storage treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| container count | int | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Claims team.
