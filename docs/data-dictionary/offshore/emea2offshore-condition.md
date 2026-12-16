# Emea2Offshore Condition

Underwriting authority limits apply to the emea2offshore condition; amounts above the limit go to a referral queue.
The emea2offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| line count | int | 5 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Underwriting team.
