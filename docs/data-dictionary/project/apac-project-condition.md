# Apac Project Condition

The apac project condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac project condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Operations team.
