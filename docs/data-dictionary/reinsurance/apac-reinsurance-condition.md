# Apac Reinsurance Condition

Every change to a apac reinsurance condition is written to the audit table with the user id and a timestamp.
The apac reinsurance condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
