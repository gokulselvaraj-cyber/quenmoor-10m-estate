# Emea Offshore Inspection

Finance reconciles the emea offshore inspection totals against the ledger at the end of each period.
The emea offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Reinsurance team.
