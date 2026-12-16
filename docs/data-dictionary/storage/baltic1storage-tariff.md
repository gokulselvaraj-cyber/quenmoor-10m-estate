# Baltic1Storage Tariff

Every change to a baltic1storage tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1storage tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
