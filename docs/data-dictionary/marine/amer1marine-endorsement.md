# Amer1Marine Endorsement

The amer1marine endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1marine endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
