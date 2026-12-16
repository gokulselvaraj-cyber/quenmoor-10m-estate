# Emea1Hull Coverage

Finance reconciles the emea1hull coverage totals against the ledger at the end of each period.
The emea1hull coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Reinsurance team.
