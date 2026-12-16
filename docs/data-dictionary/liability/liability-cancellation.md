# Liability Cancellation

The nightly batch picks up open liability cancellation records and carries them into the bordereau extract.
Every change to a liability cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
