# Iberia Storage Adjuster

The nightly batch picks up open iberia storage adjuster records and carries them into the bordereau extract.
The iberia storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 16 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Reinsurance team.
