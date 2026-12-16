# Baltic1Fleet Incident

Every change to a baltic1fleet incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1fleet incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| quantity | int | 9 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
