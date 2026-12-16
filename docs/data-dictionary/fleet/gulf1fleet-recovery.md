# Gulf1Fleet Recovery

The gulf1fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1fleet recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Finance team.
