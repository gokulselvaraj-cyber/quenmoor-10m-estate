# Emea2Liability Excess

Underwriting authority limits apply to the emea2liability excess; amounts above the limit go to a referral queue.
The emea2liability excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| status code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Underwriting team.
