# Levant2Project Binder

The nightly batch picks up open levant2project binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2project binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Claims team.
