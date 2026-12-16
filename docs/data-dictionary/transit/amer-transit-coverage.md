# Amer Transit Coverage

Every change to a amer transit coverage is written to the audit table with the user id and a timestamp.
The amer transit coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
