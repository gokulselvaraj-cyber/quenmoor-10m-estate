# Levant Reinsurance Hold

The levant reinsurance hold is created when the broker binds cover and is closed once the final settlement is posted.
The levant reinsurance hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Finance team.
