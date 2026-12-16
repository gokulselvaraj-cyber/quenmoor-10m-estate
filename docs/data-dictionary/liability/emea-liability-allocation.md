# Emea Liability Allocation

The nightly batch picks up open emea liability allocation records and carries them into the bordereau extract.
The emea liability allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
