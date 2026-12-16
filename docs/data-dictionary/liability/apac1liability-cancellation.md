# Apac1Liability Cancellation

The nightly batch picks up open apac1liability cancellation records and carries them into the bordereau extract.
Every change to a apac1liability cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| quantity | int | 9 |
| net amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
