# Transit Warranty

Finance reconciles the transit warranty totals against the ledger at the end of each period.
The transit warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Reinsurance team.
