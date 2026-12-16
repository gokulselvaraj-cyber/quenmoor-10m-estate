# Baltic Project Cession

The baltic project cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic project cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 10 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Finance team.
