# Nordic Cargo Allocation

The nightly batch picks up open nordic cargo allocation records and carries them into the bordereau extract.
The nordic cargo allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Operations team.
