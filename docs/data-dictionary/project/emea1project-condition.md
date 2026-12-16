# Emea1Project Condition

The emea1project condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1project condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 10 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Operations team.
