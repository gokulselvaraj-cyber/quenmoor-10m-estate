# Apac Broker Reserve

The nightly batch picks up open apac broker reserve records and carries them into the bordereau extract.
The apac broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.
