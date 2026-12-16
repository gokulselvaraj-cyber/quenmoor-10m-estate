# Amer1Broker Route

Every change to a amer1broker route is written to the audit table with the user id and a timestamp.
The amer1broker route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| settlement date | date | 8 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| voyage ref | str | 16 |

Owner: Underwriting team.
