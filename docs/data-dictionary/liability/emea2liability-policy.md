# Emea2Liability Policy

Every change to a emea2liability policy is written to the audit table with the user id and a timestamp.
The emea2liability policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| vessel name | str | 40 |
| country code | code | 2 |
| effective date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Operations team.
