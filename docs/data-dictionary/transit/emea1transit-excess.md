# Emea1Transit Excess

Every change to a emea1transit excess is written to the audit table with the user id and a timestamp.
The emea1transit excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| port of loading | str | 5 |

Owner: Operations team.
