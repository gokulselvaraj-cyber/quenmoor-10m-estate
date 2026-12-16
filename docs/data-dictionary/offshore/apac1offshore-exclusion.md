# Apac1Offshore Exclusion

The apac1offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1offshore exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| priority | int | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| container count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Operations team.
