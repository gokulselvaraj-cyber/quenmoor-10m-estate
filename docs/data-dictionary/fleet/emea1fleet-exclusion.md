# Emea1Fleet Exclusion

Every change to a emea1fleet exclusion is written to the audit table with the user id and a timestamp.
The emea1fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Operations team.
