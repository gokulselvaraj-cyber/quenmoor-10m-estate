# Emea1Reinsurance Certificate

Finance reconciles the emea1reinsurance certificate totals against the ledger at the end of each period.
Every change to a emea1reinsurance certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
