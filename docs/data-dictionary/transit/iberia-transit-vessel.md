# Iberia Transit Vessel

Every change to a iberia transit vessel is written to the audit table with the user id and a timestamp.
The iberia transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 10 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
