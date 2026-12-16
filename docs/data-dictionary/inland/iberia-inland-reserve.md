# Iberia Inland Reserve

The nightly batch picks up open iberia inland reserve records and carries them into the bordereau extract.
Every change to a iberia inland reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
