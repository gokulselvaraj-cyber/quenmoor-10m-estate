# Emea2Storage Inspection

Finance reconciles the emea2storage inspection totals against the ledger at the end of each period.
The emea2storage inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| container count | int | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Operations team.
