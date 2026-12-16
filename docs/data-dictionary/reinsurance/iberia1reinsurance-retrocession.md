# Iberia1Reinsurance Retrocession

Every change to a iberia1reinsurance retrocession is written to the audit table with the user id and a timestamp.
The iberia1reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| quantity | int | 9 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Reinsurance team.
