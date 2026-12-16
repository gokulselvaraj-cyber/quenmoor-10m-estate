# Apac1Reinsurance Incident

Finance reconciles the apac1reinsurance incident totals against the ledger at the end of each period.
The nightly batch picks up open apac1reinsurance incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
