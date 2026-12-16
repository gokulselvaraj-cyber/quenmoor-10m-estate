# Cargo Exclusion

The cargo exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the cargo exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| peril code | code | 4 |
| container count | int | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
