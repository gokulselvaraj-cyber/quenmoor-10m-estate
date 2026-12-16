# Levant2Hull Cancellation

Every change to a levant2hull cancellation is written to the audit table with the user id and a timestamp.
The levant2hull cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| priority | int | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| port of loading | str | 5 |

Owner: Reinsurance team.
