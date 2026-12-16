# Emea1Reinsurance Tariff

The emea1reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1reinsurance tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
