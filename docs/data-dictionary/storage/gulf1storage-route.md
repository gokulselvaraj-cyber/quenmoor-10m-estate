# Gulf1Storage Route

The nightly batch picks up open gulf1storage route records and carries them into the bordereau extract.
The gulf1storage route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
