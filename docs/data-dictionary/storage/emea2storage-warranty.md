# Emea2Storage Warranty

The emea2storage warranty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2storage warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 16 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
