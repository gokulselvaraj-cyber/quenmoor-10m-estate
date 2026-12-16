# Emea1Cargo Rate

The nightly batch picks up open emea1cargo rate records and carries them into the bordereau extract.
The emea1cargo rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Operations team.
