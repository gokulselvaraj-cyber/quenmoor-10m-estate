# Iberia Transit Claim

Every change to a iberia transit claim is written to the audit table with the user id and a timestamp.
The iberia transit claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
