# Emea1Inland Currency

Underwriting authority limits apply to the emea1inland currency; amounts above the limit go to a referral queue.
The emea1inland currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Underwriting team.
