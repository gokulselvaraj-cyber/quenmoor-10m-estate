# Gulf1Marine Carrier

The gulf1marine carrier is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1marine carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| country code | code | 2 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| line count | int | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |
| container count | int | 5 |

Owner: Operations team.
