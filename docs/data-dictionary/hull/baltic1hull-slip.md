# Baltic1Hull Slip

Underwriting authority limits apply to the baltic1hull slip; amounts above the limit go to a referral queue.
The baltic1hull slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| currency code | code | 3 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| status code | code | 3 |
| quantity | int | 9 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
