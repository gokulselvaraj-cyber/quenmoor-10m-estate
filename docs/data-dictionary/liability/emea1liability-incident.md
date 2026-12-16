# Emea1Liability Incident

Every change to a emea1liability incident is written to the audit table with the user id and a timestamp.
The emea1liability incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
