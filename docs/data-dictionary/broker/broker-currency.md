# Broker Currency

The nightly batch picks up open broker currency records and carries them into the bordereau extract.
The nightly batch picks up open broker currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |

Owner: Operations team.
