# Apac1Marine Lineslip

The apac1marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| quantity | int | 9 |
| country code | code | 2 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Operations team.
