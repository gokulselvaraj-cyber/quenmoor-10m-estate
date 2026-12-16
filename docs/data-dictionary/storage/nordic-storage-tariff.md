# Nordic Storage Tariff

The nightly batch picks up open nordic storage tariff records and carries them into the bordereau extract.
The nightly batch picks up open nordic storage tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Operations team.
