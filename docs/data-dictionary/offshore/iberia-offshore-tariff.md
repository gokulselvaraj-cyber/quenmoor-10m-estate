# Iberia Offshore Tariff

The iberia offshore tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia offshore tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| created by | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| effective date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
