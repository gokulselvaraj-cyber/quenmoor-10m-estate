# Apac Storage Accumulation

The apac storage accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac storage accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| remarks | str | 120 |

Owner: Operations team.
