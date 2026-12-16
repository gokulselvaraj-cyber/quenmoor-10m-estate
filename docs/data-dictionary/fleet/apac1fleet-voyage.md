# Apac1Fleet Voyage

Underwriting authority limits apply to the apac1fleet voyage; amounts above the limit go to a referral queue.
The apac1fleet voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
