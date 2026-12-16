# Iberia1Transit Reserve

Every change to a iberia1transit reserve is written to the audit table with the user id and a timestamp.
The iberia1transit reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Reinsurance team.
