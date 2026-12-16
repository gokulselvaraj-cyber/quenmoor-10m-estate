# Apac Storage Journal

The nightly batch picks up open apac storage journal records and carries them into the bordereau extract.
The apac storage journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
