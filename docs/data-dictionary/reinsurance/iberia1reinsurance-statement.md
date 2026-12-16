# Iberia1Reinsurance Statement

The iberia1reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1reinsurance statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
