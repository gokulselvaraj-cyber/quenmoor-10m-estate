# Apac Liability Adjuster

Every change to a apac liability adjuster is written to the audit table with the user id and a timestamp.
The apac liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Reinsurance team.
