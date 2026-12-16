# Apac1Project Vessel

Every change to a apac1project vessel is written to the audit table with the user id and a timestamp.
The apac1project vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Claims team.
