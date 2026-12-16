# Amer1Marine Hold

Underwriting authority limits apply to the amer1marine hold; amounts above the limit go to a referral queue.
The amer1marine hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
