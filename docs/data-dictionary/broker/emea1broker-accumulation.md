# Emea1Broker Accumulation

The emea1broker accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1broker accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Operations team.
