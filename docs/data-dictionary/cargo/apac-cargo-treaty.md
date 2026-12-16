# Apac Cargo Treaty

The apac cargo treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac cargo treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Reinsurance team.
