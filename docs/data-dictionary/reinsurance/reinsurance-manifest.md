# Reinsurance Manifest

The nightly batch picks up open reinsurance manifest records and carries them into the bordereau extract.
The reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
