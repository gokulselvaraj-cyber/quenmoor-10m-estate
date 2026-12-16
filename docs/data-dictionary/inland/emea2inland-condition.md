# Emea2Inland Condition

The emea2inland condition is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2inland condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| net amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| status code | code | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Underwriting team.
