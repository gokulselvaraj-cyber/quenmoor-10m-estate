# Emea2Cargo Depot

The emea2cargo depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2cargo depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Operations team.
