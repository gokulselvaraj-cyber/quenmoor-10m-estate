# Amer Inland Container

The amer inland container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer inland container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| container count | int | 5 |
| cargo class | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Claims team.
