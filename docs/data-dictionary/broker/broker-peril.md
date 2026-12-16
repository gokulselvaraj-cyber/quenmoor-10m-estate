# Broker Peril

The broker peril is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the broker peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| country code | code | 2 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| insured name | str | 60 |

Owner: Finance team.
