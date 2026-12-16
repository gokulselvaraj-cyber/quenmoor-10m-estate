# Apac1Project Currency

The apac1project currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1project currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| line count | int | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
