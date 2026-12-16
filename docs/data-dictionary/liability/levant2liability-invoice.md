# Levant2Liability Invoice

Underwriting authority limits apply to the levant2liability invoice; amounts above the limit go to a referral queue.
The levant2liability invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| port of discharge | str | 5 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
