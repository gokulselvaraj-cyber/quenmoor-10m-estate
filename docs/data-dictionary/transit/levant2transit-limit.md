# Levant2Transit Limit

The levant2transit limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2transit limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| created by | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Reinsurance team.
