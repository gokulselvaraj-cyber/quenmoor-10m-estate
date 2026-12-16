# Levant Project Tariff

The levant project tariff is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant project tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
