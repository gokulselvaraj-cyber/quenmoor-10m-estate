# Gulf1Fleet Cession

The gulf1fleet cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1fleet cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Operations team.
