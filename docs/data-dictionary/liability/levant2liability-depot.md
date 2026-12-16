# Levant2Liability Depot

The levant2liability depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2liability depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Underwriting team.
