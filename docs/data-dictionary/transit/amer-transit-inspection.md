# Amer Transit Inspection

The amer transit inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer transit inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 10 |
| container count | int | 5 |
| country code | code | 2 |
| effective date | date | 8 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
