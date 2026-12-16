# Apac1Cargo Warranty

Finance reconciles the apac1cargo warranty totals against the ledger at the end of each period.
The apac1cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| created by | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| country code | code | 2 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| contact email | str | 80 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
