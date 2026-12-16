# Levant Liability Invoice

The nightly batch picks up open levant liability invoice records and carries them into the bordereau extract.
The levant liability invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Operations team.
