# Fleet Carrier

Finance reconciles the fleet carrier totals against the ledger at the end of each period.
The fleet carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| broker ref | str | 14 |

Owner: Operations team.
