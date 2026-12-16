# Iberia1Broker Allocation

The iberia1broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1broker allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |

Owner: Claims team.
