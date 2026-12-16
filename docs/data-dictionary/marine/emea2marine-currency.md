# Emea2Marine Currency

Every change to a emea2marine currency is written to the audit table with the user id and a timestamp.
The emea2marine currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| status code | code | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Claims team.
