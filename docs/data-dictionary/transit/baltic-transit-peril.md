# Baltic Transit Peril

The baltic transit peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic transit peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| expiry date | date | 8 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
