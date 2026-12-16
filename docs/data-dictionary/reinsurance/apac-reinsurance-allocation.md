# Apac Reinsurance Allocation

The nightly batch picks up open apac reinsurance allocation records and carries them into the bordereau extract.
The apac reinsurance allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 16 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| country code | code | 2 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
