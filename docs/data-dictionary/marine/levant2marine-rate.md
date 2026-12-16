# Levant2Marine Rate

The levant2marine rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2marine rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Reinsurance team.
