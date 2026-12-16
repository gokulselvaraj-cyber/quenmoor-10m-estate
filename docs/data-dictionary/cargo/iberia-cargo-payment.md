# Iberia Cargo Payment

The nightly batch picks up open iberia cargo payment records and carries them into the bordereau extract.
The iberia cargo payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
