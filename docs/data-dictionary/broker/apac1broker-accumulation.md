# Apac1Broker Accumulation

The apac1broker accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1broker accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
