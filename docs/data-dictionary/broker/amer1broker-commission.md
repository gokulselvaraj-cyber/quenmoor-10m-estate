# Amer1Broker Commission

The amer1broker commission is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1broker commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Underwriting team.
