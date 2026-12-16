# Levant2Storage Exposure

The levant2storage exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2storage exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 16 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Operations team.
