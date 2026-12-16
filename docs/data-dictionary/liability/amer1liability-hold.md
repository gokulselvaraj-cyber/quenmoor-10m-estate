# Amer1Liability Hold

Underwriting authority limits apply to the amer1liability hold; amounts above the limit go to a referral queue.
The amer1liability hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 10 |
| created ts | ts | 26 |
| country code | code | 2 |
| priority | int | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
