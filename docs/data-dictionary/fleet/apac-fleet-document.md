# Apac Fleet Document

The apac fleet document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac fleet document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Finance team.
