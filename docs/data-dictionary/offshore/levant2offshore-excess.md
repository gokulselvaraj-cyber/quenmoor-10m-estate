# Levant2Offshore Excess

The levant2offshore excess is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2offshore excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| created by | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| effective date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |

Owner: Finance team.
