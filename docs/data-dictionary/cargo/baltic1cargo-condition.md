# Baltic1Cargo Condition

Underwriting authority limits apply to the baltic1cargo condition; amounts above the limit go to a referral queue.
The baltic1cargo condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
