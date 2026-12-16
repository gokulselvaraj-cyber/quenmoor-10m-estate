# Baltic1Hull Treaty

The baltic1hull treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| created by | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Reinsurance team.
