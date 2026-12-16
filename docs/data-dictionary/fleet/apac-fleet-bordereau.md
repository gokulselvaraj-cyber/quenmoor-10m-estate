# Apac Fleet Bordereau

The apac fleet bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac fleet bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| voyage ref | str | 16 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
