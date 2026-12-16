# Nordic Offshore Accumulation

The nightly batch picks up open nordic offshore accumulation records and carries them into the bordereau extract.
The nordic offshore accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| status code | code | 3 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Operations team.
