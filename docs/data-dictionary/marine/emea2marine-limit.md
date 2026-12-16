# Emea2Marine Limit

The emea2marine limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2marine limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
