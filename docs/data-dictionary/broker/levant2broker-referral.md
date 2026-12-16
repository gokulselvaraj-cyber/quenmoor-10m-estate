# Levant2Broker Referral

Underwriting authority limits apply to the levant2broker referral; amounts above the limit go to a referral queue.
The levant2broker referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| created by | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Finance team.
