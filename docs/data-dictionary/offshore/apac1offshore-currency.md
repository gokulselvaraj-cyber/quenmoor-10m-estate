# Apac1Offshore Currency

The apac1offshore currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1offshore currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Underwriting team.
