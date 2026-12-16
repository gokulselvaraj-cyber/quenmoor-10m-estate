# Amer1Marine Voyage

The amer1marine voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1marine voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Finance team.
