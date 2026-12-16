# Cargo Invoice

The cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.
The cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 10 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Finance team.
