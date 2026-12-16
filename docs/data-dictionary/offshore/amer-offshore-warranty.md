# Amer Offshore Warranty

Finance reconciles the amer offshore warranty totals against the ledger at the end of each period.
The amer offshore warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| created by | str | 12 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
