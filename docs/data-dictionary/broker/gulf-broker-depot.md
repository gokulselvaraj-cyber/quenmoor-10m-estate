# Gulf Broker Depot

Finance reconciles the gulf broker depot totals against the ledger at the end of each period.
The gulf broker depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
