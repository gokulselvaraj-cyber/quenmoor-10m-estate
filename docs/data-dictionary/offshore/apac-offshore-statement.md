# Apac Offshore Statement

The apac offshore statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac offshore statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
