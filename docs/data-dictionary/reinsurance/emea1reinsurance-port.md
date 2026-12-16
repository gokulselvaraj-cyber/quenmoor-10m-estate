# Emea1Reinsurance Port

Every change to a emea1reinsurance port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
