# Liability Quote

The liability quote is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open liability quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| effective date | date | 8 |
| container count | int | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Underwriting team.
