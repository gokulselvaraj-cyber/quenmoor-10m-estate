# Baltic1Project Binder

Underwriting authority limits apply to the baltic1project binder; amounts above the limit go to a referral queue.
The baltic1project binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |

Owner: Claims team.
