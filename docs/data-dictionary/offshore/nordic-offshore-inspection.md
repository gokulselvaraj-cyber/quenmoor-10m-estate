# Nordic Offshore Inspection

The nordic offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic offshore inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Finance team.
