# Apac Inland Retrocession

The apac inland retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac inland retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Underwriting team.
